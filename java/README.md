# Java part (Lab 4): Inheritance hierarchy for board-game tournament

Domain: board-game tournament management (chess and checkers).

## Class hierarchy

| Class               | Role                                                                 |
|---------------------|----------------------------------------------------------------------|
| `BaseGame`          | `abstract` base class, static ID counter, `protected formatHeader()`, `registerIn()` passing `this` |
| `ChessGame`         | Subclass (chess): `super(...)`, `this(...)`, `@Override describe()` calling `super.describe()`, `shallowCopy()` & deep copy constructor, `equals`/`hashCode` |
| `CheckersGame`      | `final` subclass (checkers): `@Override describe()` without `super.describe()`, deep copy constructor, `equals`/`hashCode` |
| `Ruleset`           | Shared regulation object demonstrating shallow vs deep copy          |
| `TournamentCatalog` | Receives `BaseGame` via `registerIn()` (passing `this`)              |
| `Player`, `Match`, `Result`, `MatchProtocol` | Existing domain classes from Lab 3           |

## Build and run (Git Bash, JDK 19+)

```bash
cd java
javac -encoding UTF-8 -d out src/tournament/*.java
java -Dstdout.encoding=UTF-8 -cp out tournament.Main
```
