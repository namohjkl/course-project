# C++ part (Lab 7): STL containers, algorithms, views, variant, lambdas & std::function (C++20)

Domain: board-game tournament management (chess and checkers).

## Key additions in Lab 7

| Feature | Usage in project |
|---------|------------------|
| `std::array<TournamentPoints, 3>` | Fixed outcome awards table (Win / Draw / Loss) |
| `std::vector<std::unique_ptr<BaseGame>>`, `std::vector<MatchRecord>` | Polymorphic game list (replaced raw array from Lab 4) and match history |
| `std::list<std::string>` | Player waitlist with mid-list removal |
| `std::map<std::string, TournamentPoints>` | Alphabetical tournament standings by player name |
| `std::span<const TournamentPoints>` | Non-owning view in `SumPoints(...)` accepting vector, slice, and array |
| Algorithms & views | `sort`, `find`, `find_if`, `min_element`, `max_element`, `copy`, `copy_if`, `remove`/`erase`, `remove_if`/`erase`, `transform`, `any_of`, `views::filter`, `views::transform` |
| `std::variant` + `std::visit` | `MatchResolution` (`NormalWin`, `AgreedDraw`, `TechnicalForfeit`) |
| Lambdas & `std::function` | Captures `[minWins]`, `[&minWins]`, `[this]` (`TournamentJournal`), generic lambda (`auto`), `LambdaScorer` with `std::function` field |

## Build and run (Git Bash, MSYS2 UCRT64 g++, C++20)

```bash
cd cpp
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp player.cpp result.cpp match.cpp ruleset.cpp tournament_catalog.cpp base_game.cpp chess_game.cpp checkers_game.cpp exhibition_game.cpp scoring_policies.cpp game_finder.cpp -o tournament
./tournament
```
