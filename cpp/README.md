# C++ part (Lab 4): Inheritance hierarchy for board-game tournament

Domain: board-game tournament management (chess and checkers).

## Class hierarchy

| Class               | Role                                                                 |
|---------------------|----------------------------------------------------------------------|
| `BaseGame`          | Abstract base class (`Base*`), holds `Ruleset` via `shared_ptr`, static ID counter, `protected FormatHeader()`, virtual destructor, Rule of Five |
| `ChessGame`         | Derived class (chess): overrides `Describe()` calling `BaseGame::Describe()`, supports `ShallowCopy()` and deep `Clone()` |
| `CheckersGame`      | `final` derived class (checkers): overrides `Describe()` without calling `BaseGame::Describe()`, supports deep `Clone()` |
| `Ruleset`           | Shared regulation config (Rule of Zero) used to demonstrate shallow vs deep copying |
| `TournamentCatalog` | Receives `const BaseGame&` via `RegisterIn()` to demonstrate passing `*this` (Rule of Zero) |
| `Player`, `Match`, `Result` | Existing domain classes from Lab 3 (smart pointers only, no `new`/`delete`) |

## Build and run (Git Bash, MSYS2 UCRT64 g++)

```bash
cd cpp
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp player.cpp result.cpp match.cpp ruleset.cpp tournament_catalog.cpp base_game.cpp chess_game.cpp checkers_game.cpp -o tournament
./tournament
```
