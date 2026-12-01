# Java part: tournament of board games (chess / checkers)

The same three classes as in the C++ part, written in Java style:

| Class    | Role                                 | Relation                                              |
|----------|--------------------------------------|-------------------------------------------------------|
| `Player` | tournament participant, keeps W/D/L  | aggregated by `Match`, created outside and passed in  |
| `Match`  | game between two players             | aggregates 2 `Player`, creates its own `Result`       |
| `Result` | outcome of a match                   | composition: created in the `Match` constructor       |

`MatchProtocol` is a small helper (`AutoCloseable`) that shows resource release without a destructor.

Rule checked: a result can be recorded only for a match that is `IN_PROGRESS`;
a finished match can't be started again; a recorded result can't be changed.
Подробное описание находится в [`docs/lab03-java.md`](../docs/lab03-java.md).

## Build and run (Git Bash, JDK 19+)

```bash
cd java
javac -encoding UTF-8 -d out src/tournament/*.java
java -Dstdout.encoding=UTF-8 -cp out tournament.Main
```
