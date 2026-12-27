# Learning Platform — Course & Prerequisite Manager (C)

A modular C11 project implementing a learning platform that manages courses, prerequisites, student enrollments, and recent course access using core data structures.

## Data Structures & Operations

| Requirement | Implementation | Files |
|---|---|---|
| Course dependencies | **Directed Graph** (adjacency list + cycle detection) | `include/graph.h`, `src/graph.c` |
| Course ordering | **Topological Sort** (Kahn's algorithm) | `src/graph.c` |
| Student details | **Singly Linked List** (enrollment & prerequisite checks) | `include/student.h`, `src/student.c` |
| Recently accessed courses | **Stack** (move-to-top recent history) | `include/stack.h`, `src/stack.c` |
| Course search | **Hash Table** (case-insensitive DJB2 + chaining) | `include/hash.h`, `src/hash.c` |

## Build & Run (Windows PowerShell)

```powershell
.\build.ps1
.\build\test_platform.exe
.\build\learning_platform.exe
```

## Build & Run (Make / Unix)

```sh
make test
./build/learning_platform
```
