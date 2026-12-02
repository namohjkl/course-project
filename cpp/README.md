# C++ part (Lab 6): Static polymorphism (C++20)

Domain: board-game tournament management (chess and checkers).

## Key additions in Lab 6

| Component | Role |
|-----------|------|
| `FindGame(games, title)` / `FindGame(games, id)` | Function overloading by parameter type (`game_finder.hpp/.cpp`) |
| `TournamentPoints` | Value class (half-points) with `+=`, `*=`, `+`, `*` (symmetric), C++20 `<=>`, and `friend operator<<` (`tournament_points.hpp`) |
| `ChessGame::operator==` | Content equality (`!=` synthesized by C++20) |
| `operator<<(ostream&, const BaseGame&)` | Stream output for the `BaseGame` hierarchy via virtual `Describe()` |
| `WinRatePercent<T>` | Free template function constrained by C++20 concept `Numeric` (`tournament_math.hpp`) |
| `TimedArena<T>` | Template class constrained by `std::derived_from<T, ITimedGame>` with non-template methods and template method `TakeAll<U>` (`timed_arena.hpp`) |

## Build and run (Git Bash, MSYS2 UCRT64 g++, C++20)

```bash
cd cpp
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp player.cpp result.cpp match.cpp ruleset.cpp tournament_catalog.cpp base_game.cpp chess_game.cpp checkers_game.cpp exhibition_game.cpp scoring_policies.cpp game_finder.cpp -o tournament
./tournament
```
