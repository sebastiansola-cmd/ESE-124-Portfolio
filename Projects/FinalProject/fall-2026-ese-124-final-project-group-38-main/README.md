# Maze Explorer — BFS & DFS in C with hand-written Queue and Stack

A C11 program that will load grid mazes, lets you play them against a 60-second clock, and solves them with breadth-first search (Queue) and iterative depth-first search (Stack).

![Part B tests](https://github.com/sebastiansola-cmd/fall-2026-ese-124-final-project-group-38/actions/workflows/part_b.yml/badge.svg)

ESE 124, Fall 2026 · Final project · Group 38 · Sebastian Sola

![BFS trace on m2_loops](part_b/media/bfs_m2_loops.gif)

## What I built

- **Queue and Stack ADTs** (`src/queue.c`, `src/stack.c`): opaque structs, used only through their headers.
- **Maze loader** (`src/maze.c`): validates every file; bad input gets a one-line error and exit code 1.
- **BFS and iterative DFS** (`src/search.c`): shortest path, step count, farthest cell, and a step-by-step trace.
- **Play mode** (`src/game.c`): a 60-second game with points to collect.
- **Part B** (details in [`part_b/README.md`](part_b/README.md)): unit tests + CI (E1), memory-safety check (E2), zero-warning gcc/clang builds (E3), maze generator (P1), benchmark (P2).

## Build and run

    make                                   # builds ./maze
    ./maze bfs mazes/m1_small.txt          # shortest path + farthest cell
    ./maze dfs mazes/m1_small.txt --trace  # every step of the search
    ./maze compare mazes/m2_loops.txt      # BFS vs DFS table
    ./maze play mazes/m1_small.txt         # the game (arrows/WASD, q quits)
    ./maze gen 21 41 7 > my_maze.txt       # generate a maze
    ./grade.sh                             # Part A autograder: 23/23

## Results — BFS vs DFS on the 5 public mazes

| Maze | BFS steps | BFS path | BFS max queue | DFS steps | DFS path | DFS max stack | Exit reached |
|---|---:|---:|---:|---:|---:|---:|---|
| `m1_small` | 21 | 16 | 2 | 25 | 16 | 3 | yes |
| `m2_loops` | 18 | 9 | 3 | 18 | 17 | 4 | yes |
| `m3_no_exit` | 15 | — | 3 | 15 | — | 4 | no |
| `m4_ragged` | 17 | 12 | 2 | 13 | 12 | 3 | yes |
| `m5_bad` | — | — | — | — | — | — | rejected (no `S`) |

## Queue and Stack design

**Queue: circular array that doubles when full.** `head` moves forward with `% capacity`, so enqueue and dequeue are O(1) with no shifting. When full, it copies its items into an array twice as big. I chose an array over a linked list because it needs one `malloc` per doubling instead of one per cell and has no per-node pointers to leak.

**Stack: array that doubles when full.** Push and pop work at `top`, O(1), and it grows the same way as the queue.

## Resume bullet

> Implemented BFS/DFS path planning in C with custom queue and stack ADTs; added CI-run unit tests, zero-warning gcc/clang builds and a clean AddressSanitizer run, and benchmarked both searches on mazes up to 1,000,000 cells (≈14 ms, in linear time).
