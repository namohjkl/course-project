# Java part (Lab 5): Polymorphism, interfaces, configuration, and exceptions

Domain: board-game tournament management (chess and checkers).

## Architecture

| Class / Interface          | Role                                                                         |
|----------------------------|------------------------------------------------------------------------------|
| `TimedGame`                | Interface (no `I` prefix in Java): tournament clock contract                 |
| `ScoringPolicy`            | Interface: scoring behavior contract                                         |
| `BaseGame`                 | `abstract` class implementing `Comparable<BaseGame>`, static `categoryLabel()` |
| `ChessGame`                | `extends BaseGame implements TimedGame`                                      |
| `CheckersGame`             | `final`, `extends BaseGame implements TimedGame`                             |
| `ExhibitionGame`           | `final`, `extends BaseGame` (no `TimedGame`, used for `instanceof`)          |
| `TournamentScorer`         | Static & dynamic configuration with `ScoringPolicy`                          |
| `ClassicScoringPolicy`, `BilbaoScoringPolicy`, `KnockoutScoringPolicy` | Scoring policy implementations |
| `TournamentException`, `MatchStateException`, `InvalidParticipantException` | Custom exception hierarchy (`RuntimeException`) |
| `Player`, `Match`, `Result`| Existing domain classes; rule checks throw custom exceptions                 |

## Build and run (Git Bash, JDK 19+)

```bash
cd java
javac -encoding UTF-8 -d out src/tournament/*.java
java -Dstdout.encoding=UTF-8 -cp out tournament.Main
```
