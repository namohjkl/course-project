# Lab 3, part 2 (C++): smart pointers

Topic: board-game tournament management (chess / checkers). Classes: `Player`, `Match`, `Result`.

## 1. Ownership table

Every raw pointer from lab 2 (classes and `main`):

| Where was the pointer | Points to | Who owns it | Replaced by | Why |
|---|---|---|---|---|
| `Match::m_p1`, `Match::m_p2` (`Player*`) | player created outside | the tournament (`main`), many users: `main`, several matches | `std::weak_ptr<Player>` in `Match`; owner is `std::shared_ptr<Player>` | the match only uses players (aggregation) and must not keep them alive; if a player withdraws, `lock()` returns empty and the match refuses to start |
| `Player* alice`, `bob` as arguments `&alice` | players | `main` | `std::shared_ptr<Player>` via `std::make_shared` | several matches reference one player, the object must live while somebody owns it |
| `Match* dynMatch = new Match` | match | one owner (`main`) | `std::unique_ptr<Match>` via `std::make_unique` | single owner, ownership is passed with `std::move` |
| `Player* playersArr = new Player[2]` | array of players | `main` | `std::unique_ptr<Player[]>` via `std::make_unique<Player[]>(2)` | one owner, `delete[]` is called automatically |
| `Player** pDynArr = new Player*[2]` | array of pointers to dynamic players | `main` | `std::unique_ptr<std::unique_ptr<Player>[]>` | one owner of the array and one owner per player |
| `Player& refAlice`, `Player* ptrBob` | players | not owners | plain reference / pointer in functions `ShowByReference`, `ShowByPointer` | allowed only as parameters of functions that don't own and don't store the object |
| `Result m_result` (composition) | - | `Match` | not changed | a field by value is already the most reliable ownership |

All three pointers are used: `unique_ptr` (match, arrays), `shared_ptr` (players), `weak_ptr` (aggregation in `Match`).
There is no `new` / `delete` in the project, objects are created by `make_unique` / `make_shared`.

## 2. Program output

```text
=== 1. Players (shared_ptr: registered in the tournament) ===
[ctor] Player created: Alice
[ctor] Player created: Bob
Player{Alice} W:0 D:0 L:0 points=0
Player{Bob} W:0 D:0 L:0 points=0
alice.use_count() = 1

=== 2. Composition: Result dies together with Match (nested block) ===
[ctor] Result created
[ctor] Match created: Alice vs Bob
Match{Alice vs Bob} state=Planned result=None
Match started: Alice vs Bob
Match finished: Draw
HasResult=true outcome=Draw
-- leaving block --
[dtor] Match destroyed: Alice vs Bob
[dtor] Result destroyed
Players are alive after the match is destroyed (aggregation):
Player{Alice} W:0 D:1 L:0 points=0.5
Player{Bob} W:0 D:1 L:0 points=0.5
weak_ptr in Match did not change use_count: 1

=== 3. unique_ptr: single owner, std::move, no delete ===
[ctor] Result created
[ctor] Match created: Alice vs Bob
Match started: Alice vs Bob
after std::move: dynMatch is empty
Match finished: FirstWin
Match{Alice vs Bob} state=Finished result=FirstWin
-- leaving block --
[dtor] Match destroyed: Alice vs Bob
[dtor] Result destroyed
Match was destroyed by unique_ptr; players are alive:
Player{Alice} W:1 D:1 L:0 points=1.5

=== 4. Rule check: can't finish a match that is not started ===
[ctor] Result created
[ctor] Match created: Alice vs Bob
Match{Alice vs Bob} state=Planned result=None
[rule] Can't finish: match is Planned, not InProgress
Match started: Alice vs Bob
Match finished: SecondWin
[rule] Can't start: match is Finished, not Planned
Match{Alice vs Bob} state=Finished result=SecondWin

=== 5. shared_ptr: use_count grows on copy and drops when the copy dies ===
bob.use_count() = 1
after copy:      bob.use_count() = 2
changed through secondOwner, seen through bob: Player{Bob} W:2 D:1 L:1 points=2.5
  by reference: Player{Bob} W:2 D:1 L:1 points=2.5
  by pointer:   Player{Bob} W:2 D:1 L:1 points=2.5
-- leaving block --
after block:     bob.use_count() = 1

=== 6. weak_ptr: player withdraws, match notices it ===
[ctor] Player created: Carol
[ctor] Result created
[ctor] Match created: Carol vs Bob
lock(): Carol is alive, use_count while locked = 2
Carol withdraws from the tournament (last owner resets):
[dtor] Player destroyed: Carol
lock(): empty pointer - Carol no longer exists, expired=true
[rule] Can't start: one of the players no longer exists (withdrawn)
Match{<withdrawn> vs Bob} state=Planned result=None

=== 7. Dynamic array of objects: unique_ptr<Player[]> ===
[ctor] Player created: noname
[ctor] Player created: noname
Player{noname} W:0 D:0 L:0 points=0
Player{noname} W:0 D:0 L:0 points=0
-- leaving block --
[dtor] Player destroyed: noname
[dtor] Player destroyed: noname

=== 8. Array of dynamic objects: unique_ptr<unique_ptr<Player>[]> ===
[ctor] Player created: Dave
[ctor] Player created: Eve
Player{Dave} W:0 D:0 L:0 points=0
Player{Eve} W:0 D:0 L:0 points=0
-- leaving block --
[dtor] Player destroyed: Eve
[dtor] Player destroyed: Dave

=== End of main: remaining objects are destroyed in reverse order ===
[dtor] Match destroyed: <withdrawn> vs Bob
[dtor] Result destroyed
[dtor] Match destroyed: Alice vs Bob
[dtor] Result destroyed
[dtor] Player destroyed: Bob
[dtor] Player destroyed: Alice
```

## 3. Explanation: when and why each object is destroyed

- **Section 2 (composition).** `localMatch` lives on the stack in a block. At `}` the destructor of `Match` runs first (message `Match destroyed`), then the destructors of its fields in reverse order of declaration, so `Result destroyed` comes second. Players are not touched: `Match` holds only `weak_ptr`, `use_count()` stays 1.
- **Section 3 (`unique_ptr`).** The match is created by `make_unique`. After `std::move` the old pointer `dynMatch` is empty, the new owner is `organizerMatch`. At the end of the block the owner dies and deletes the match (Match, then Result); no `delete` is written.
- **Section 4 (rule).** `Finish` on a planned match is refused, after `Start` it works, a second `Start` of a finished match is refused.
- **Section 5 (`shared_ptr`).** `use_count()` is 1, a copy makes it 2, after the block where the copy dies it is 1 again. A change made through the copy is visible through the original: it is one object.
- **Section 6 (`weak_ptr`).** While Carol has an owner, `lock()` returns a valid pointer and `use_count` is temporarily 2. After `carol.reset()` the last owner is gone, so `[dtor] Player destroyed: Carol` is printed, `lock()` returns empty and `Match::Start` correctly refuses to start the match (no dangling pointer, unlike lab 2).
- **Section 7 (`unique_ptr<Player[]>`).** Two default-constructed players are destroyed at the end of the block automatically.
- **Section 8 (array of dynamic objects).** Elements of the array are destroyed in reverse order (Eve, then Dave) when the array owner leaves the block.
- **End of `main`.** Local objects are destroyed in reverse order of creation: `carolMatch` (its `Result` after it), `ruleMatch`, then `bob` and `alice` (`shared_ptr` count reaches 0). So players are destroyed after all matches that referenced them.
