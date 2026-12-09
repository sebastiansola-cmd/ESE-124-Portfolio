# Part B – My add-ons

Put ALL your Part B work in this `part_b/` folder: code, scripts, extra maze files,
screenshots, charts, reports. There is no autograder for Part B, because everyone
picks different add-ons. You test it yourself and show the evidence at your lab
presentation.

Rules (from the handout):
- Every add-on must reuse your Part A Queue and Stack (or extend them).
  Using a library container instead gives zero for that add-on.
- Part A (`src/`, `include/`) must still pass `./grade.sh` after you add Part B.
  If you need a new mode in `./maze` (e.g. `./maze gen`), keep all Part A output unchanged.

## 1. Add-ons I chose

| ID (e.g. E1, P1, R2) | Add-on | Points | Folder / files |
| --- | --- | --- | --- |
| E1 | Unit tests + CI | 10 | `part_b/tests/test_partb.c`, `.github/workflows/part_b.yml` |
| E2 | Memory-safe C | 5 | `part_b/e2_memory/` |
| E3 | Zero-warning build | 5 | `Makefile` (`gcc`, `clang`) |
| P1 | Maze generator | 10 | `part_b/gen.c`, `part_b/gen.h`, `src/main.c` (`gen` mode) |
| P2 | Benchmark report | 10 | `part_b/bench/` |

Total: 40 points (30 needed, up to +10 bonus)

## 2. How to build and run my Part B

Write the exact commands, so the TA can copy and paste them:

```bash
# example:
# gcc -std=c11 -Wall -Wextra -Iinclude -o part_b/astar part_b/astar.c src/queue.c src/stack.c
# ./part_b/astar mazes/m2_loops.txt

make partb-test          # E1: unit tests
make memcheck            # E2: AddressSanitizer + UBSan
make gcc                 # E3: gcc, warnings are errors
make clang               # E3: clang, warnings are errors
./maze gen 21 41 7       # P1: generate a maze (after make)
make bench               # P2: benchmark
```

## 3. How I tested it and what I got

For each add-on: what you ran, what you expected, what you got.
Put screenshots and charts in this folder and link them here, e.g. `![chart](benchmark.png)`.

- **E1:** I ran `make partb-test` to test my queue, stack, and
  searching algorithms, including whether both containers could
  grow past their original capacity. All 53 checks passed
  (33,093 individual assertions), GitHub Actions also runs these
  tests on every push, with the badge shown in the main README.

- **E2:** I ran `make memcheck` to check for memory errors and
  leaks using AddressSanitizer and UBSan. I tested all program
  modes, invalid inputs, and mazes up to 1000×1000. As expected,
  all 37 runs finished without reported memory errors and/or leaks.

  ![AddressSanitizer report](e2_memory/asan_report.png)

- **E3:** I ran `make gcc` and `make clang` to make sure the
  program compiled without warnings. Both builds used
  `-std=c11 -Wall -Wextra -Werror` and compiled successfully
  without any warnings.

- **P1:** I used randomized DFS and my stack to generate mazes
  through `./maze gen ROWS COLS SEED`. I tested whether using
  the same dimensions and seed produced the same maze and
  whether the generated mazes could be solved using `./maze bfs`.
  Both tests concluded with the expected results.

- **P2:** I compared the execution time and maximum container
  size of BFS and DFS on different maze sizes, and both algorithms
  had similar execution times, but their container sizes
  differed significantly. The full results and analysis can
  be found in [`bench/REPORT.md`](bench/REPORT.md).

  ![Benchmark chart](bench/chart.png)

## 4. AI use (Part B only)

| Tool | What I asked about | What I kept |
| --- | --- | --- |
| Claude AI | Makefile targets | Part B lines in `Makefile` |
| Claude AI | Benchmark chart, GIF. | `part_b/bench/chart.png`, `part_b/media/` |
