# P2 – Benchmark report: BFS vs DFS from 10×10 to 1000×1000

![BFS vs DFS benchmark](chart.png)

## How it was measured

- `make bench` builds `part_b/bench/bench.c` and writes `results.csv`; `python3 part_b/bench/plot.py` draws `chart.png`.
- Every search is the real Part A `search_run` (BFS on my Queue, DFS on my Stack), no trace output.
- Square mazes of side 10, 20, 50, 100, 200, 500 and 1000, three kinds:
  - **perfect** – made by my P1 generator (`gen_build`, seed 1): exactly one path between any two cells. S is the top-left room, E the bottom-right room.
  - **open** – an empty room (walls only on the border), E in the far corner.
  - **no-exit** – the same empty room with no E, so both searches must visit every cell. This is the worst case for memory.
- Time is CPU time (`clock()`), averaged over repeated runs until at least 0.25 s had passed (at least 3 runs).
- Machine: Intel Xeon @ 2.30 GHz (2 cores), Ubuntu 24.04, gcc 13.3 `-O2`. Absolute times change from machine to machine; the shape of the curves does not.

## Results

`V` = open cells (graph vertices), `E` = pairs of neighboring open cells (graph edges).

| Maze | Size | V | E | Algo | Steps | Path | max_container | ms |
|---|---|---:|---:|---|---:|---:|---:|---:|
| perfect | 10×10 | 31 | 30 | BFS | 19 | 16 | 2 | 0.001 |
| perfect | 10×10 | 31 | 30 | DFS | 19 | 16 | 2 | 0.001 |
| perfect | 100×100 | 4,801 | 4,800 | BFS | 2,056 | 1232 | 8 | 0.041 |
| perfect | 100×100 | 4,801 | 4,800 | DFS | 4,183 | 1232 | 44 | 0.079 |
| perfect | 1000×1000 | 498,001 | 498,000 | BFS | 203,138 | 73820 | 20 | 6.999 |
| perfect | 1000×1000 | 498,001 | 498,000 | DFS | 302,065 | 73820 | 1,868 | 6.398 |
| open | 1000×1000 | 996,004 | 1,990,012 | BFS | 996,004 | 1994 | 998 | 14.665 |
| open | 1000×1000 | 996,004 | 1,990,012 | DFS | 1,995 | 1994 | 1,993 | 0.225 |
| no-exit | 10×10 | 64 | 112 | BFS | 64 | -1 | 8 | 0.001 |
| no-exit | 10×10 | 64 | 112 | DFS | 64 | -1 | 28 | 0.001 |
| no-exit | 100×100 | 9,604 | 19,012 | BFS | 9,604 | -1 | 98 | 0.135 |
| no-exit | 100×100 | 9,604 | 19,012 | DFS | 9,604 | -1 | 4,753 | 0.138 |
| no-exit | 1000×1000 | 996,004 | 1,990,012 | BFS | 996,004 | -1 | 998 | 14.263 |
| no-exit | 1000×1000 | 996,004 | 1,990,012 | DFS | 996,004 | -1 | 497,503 | 14.067 |

All 42 runs (every size) are in [`results.csv`](results.csv).

## What it shows

**Time is O(V + E), so it grows linearly with the maze.** Because a cell is marked visited the moment it is enqueued or pushed, every open cell enters the container at most once and leaves it at most once, and each removal looks at no more than 4 neighbors, so every edge is examined at most twice. A grid cell has at most 4 neighbors, so E ≤ 2V and O(V + E) is simply O(V): ten times more cells means about ten times more time. The data agrees: from 2,000 to 1,000,000 steps the cost stays between about 14 and 35 nanoseconds per step (the slow creep at the largest sizes is the cache, not the algorithm), and on the no-exit room, where both searches visit all 996,004 cells, BFS and DFS take the same 14 ms. The perfect mazes also confirm the generator: every one has E = V − 1 exactly, which is what a tree (one path between any two cells) must have. On the open room *with* an exit, DFS finishes in 0.2 ms against BFS's 14.7 ms because its Left/Down preference happens to walk straight to the far corner – but its path is not guaranteed to be shortest, and on `m2_loops` the same preference costs 17 moves against BFS's 9.

**DFS stack depth can reach the order of V; the BFS queue cannot.** The BFS queue only ever holds the current frontier – the cells at distance d and d + 1 from S – which in an n×n room is one diagonal, about n = √V cells (998 for a million cells). The DFS stack holds every cell that has been discovered but not yet explored: each pop pushes up to three new neighbors, and DFS dives deep before it comes back for them, so they pile up. In the empty room with no exit the stack reached **497,503 cells – 49.9 % of V** – at every size, a straight line with slope 1 on the log-log chart. In the worst case (for example a long one-cell-wide corridor that DFS walks to the end before backtracking) the stack, or a recursive DFS's call stack, has to remember the whole path, which can be almost all V cells. That is why my DFS uses an explicit, growing Stack on the heap instead of recursion: a recursive DFS on a 1000×1000 maze would need hundreds of thousands of nested calls and would overflow the program's call stack, while my Stack just grows. In the perfect mazes both containers stay small (BFS ≤ 20, DFS 1,868) because one-cell-wide corridors leave few side branches waiting.
