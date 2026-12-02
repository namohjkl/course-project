# Java part (Lab 6): Static polymorphism & generics

Domain: board-game tournament management (chess and checkers).

## Key additions in Lab 6

| Component | Role |
|-----------|------|
| `GameFinder.find(games, title)` / `find(games, id)` | Method overloading by parameter type |
| `TournamentPoints` (`record`) | Value type with `plus`, `times`, `compareTo`, `toString`, and package-private `rawHalfPoints()` |
| `TournamentAudit` | Same-package helper demonstrating package-private access (Java analog of `friend`) |
| `TournamentMath.winRatePercent<T extends Number>` | Generic method bounded by `Number` |
| `TimedArena<T extends TimedGame>` | Generic class with non-generic methods and generic method `<U extends T> takeAll(TimedArena<U>)` |

## Build and run (Git Bash, JDK 19+)

```bash
cd java
javac -encoding UTF-8 -d out src/tournament/*.java
java -Dstdout.encoding=UTF-8 -cp out tournament.Main
```
