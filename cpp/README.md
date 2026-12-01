# C++ part: tournament of board games (chess / checkers)

Domain: board-game tournament management. Three classes:

| Class    | Role                                   | Relation                                                   |
|----------|----------------------------------------|------------------------------------------------------------|
| `Player` | tournament participant, keeps W/D/L    | owned by `shared_ptr`, observed by `Match` via `weak_ptr`  |
| `Match`  | game between two players               | aggregates 2 `Player`, owns its `Result`                   |
| `Result` | outcome of a match                     | part of `Match` (composition, field by value)              |

Rule checked: a result can be recorded only for a match that is `InProgress`;
a finished match can't be started again; a recorded result can't be changed.

Lab 3, part 2: the project contains no `new` / `delete`, only smart pointers
(`unique_ptr`, `shared_ptr`, `weak_ptr`). Подробное описание и таблица владения находятся в
[`docs/lab03-cpp.md`](../docs/lab03-cpp.md).

## Build and run (Git Bash, MSYS2 UCRT64 g++)

```bash
cd cpp
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp player.cpp result.cpp match.cpp -o tournament
./tournament
```
