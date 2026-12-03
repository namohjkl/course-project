# course-project

## Description
Board-game tournament management system (chess / checkers): players, matches, results,
tournament table. Console application, no network and no GUI.

## Tech stack
- C++ (main part, `cpp/`)
- Java (second language, `java/`)

## Repository structure
- `cpp/` - C++ sources
- `java/` - Java sources
- `docs/` - документация и описания лабораторных работ

## Labs
| Lab | Branch | What |
|-----|--------|------|
| 2 | `lab-02` | C++: classes, composition, aggregation, raw pointers |
| 3 | `lab-03-java` | Java port: garbage collector, references, `AutoCloseable` |
| 3 | `lab-03-cpp` | C++: smart pointers instead of raw pointers |

## Build / Run
Run all commands from Git Bash.

### C++ (MSYS2 UCRT64 g++)
```bash
cd cpp
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp player.cpp result.cpp match.cpp -o tournament
./tournament
```

### Java (JDK 19+)
```bash
cd java
javac -encoding UTF-8 -d out src/tournament/*.java
java -Dstdout.encoding=UTF-8 -cp out tournament.Main
```
