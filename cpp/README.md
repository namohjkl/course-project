# C++ part (Lab 5): Polymorphism, interfaces, configuration, and exceptions

Domain: board-game tournament management (chess and checkers).

## Architecture

| Class / Interface          | Role                                                                          |
|----------------------------|-------------------------------------------------------------------------------|
| `ITimedGame`               | Interface (`I*`, no fields, virtual destructor): tournament clock contract    |
| `IScoringPolicy`           | Interface (`I*`, no fields, virtual destructor): scoring behavior contract    |
| `BaseGame`                 | Abstract base class (`Base*`), non-virtual `GetCategory()` vs virtual `Describe()` |
| `ChessGame`                | Multiple inheritance (`BaseGame` + `ITimedGame`), hides `GetCategory()`       |
| `CheckersGame`             | `final` + multiple inheritance (`BaseGame` + `ITimedGame`)                    |
| `ExhibitionGame`           | `final`, inherits only `BaseGame` (no `ITimedGame`, used for `dynamic_cast`)  |
| `TournamentScorer`         | Configured with `std::unique_ptr<IScoringPolicy>` (static & dynamic config)   |
| `ClassicScoringPolicy`, `BilbaoScoringPolicy`, `KnockoutScoringPolicy` | Scoring policy implementations |
| `TournamentError`, `MatchStateError`, `InvalidParticipantError` | Domain exception hierarchy (`std::runtime_error` / `std::logic_error`) |
| `Player`, `Match`, `Result`| Existing domain classes; rule checks throw domain exceptions                  |

## Build and run (Git Bash, MSYS2 UCRT64 g++)

```bash
cd cpp
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp player.cpp result.cpp match.cpp ruleset.cpp tournament_catalog.cpp base_game.cpp chess_game.cpp checkers_game.cpp exhibition_game.cpp scoring_policies.cpp -o tournament
./tournament
```
