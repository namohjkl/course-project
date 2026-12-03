# Java part (Lab 7): Collections, Stream API, sealed interface, lambdas & Function

Domain: board-game tournament management (chess and checkers).

## Key additions in Lab 7

| Feature | Usage in project |
|---------|------------------|
| Collections | `TournamentPoints[]`, `ArrayList<BaseGame>`, `ArrayList<MatchRecord>`, `LinkedList<String>`, `TreeMap<String, TournamentPoints>`, `List.subList` |
| Stream API & `Collections` | `Collections.min/max`, `contains/indexOf/findFirst`, `new ArrayList<>(...)`, `filter().toList()`, `remove/removeIf`, `sort(Comparator)`, `filter().map()`, `anyMatch` |
| `sealed interface` + `record` + `switch` | `MatchResolution` (`NormalWin`, `AgreedDraw`, `TechnicalForfeit`) |
| Lambdas & `Function<T, R>` | Effectively-final variable capture, `TournamentJournal`, `LambdaScorer` with `Function<MatchRecord, TournamentPoints>`, generic helper `printAll` |

## Build and run (Git Bash, JDK 21+)

```bash
cd java
javac -encoding UTF-8 -d out src/tournament/*.java
java -Dstdout.encoding=UTF-8 -cp out tournament.Main
```
