/* Part B, P2: times the Part A BFS and DFS (search_run) on generated mazes
 * from 10x10 to 1000x1000 and prints one CSV row per run.
 *   perfect: P1 generator (one path between any two cells)
 *   open:    an empty room, walls only on the border, E in the far corner
 *   no-exit: the same room with no E, so both searches visit every cell
 *            (worst case for the DFS stack depth)
 * Run from the repository root: make bench   (writes part_b/bench/results.csv) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "gen.h"
#include "maze.h"
#include "search.h"

static int open_room(int n, int with_exit, Maze *m)
{
    memset(m, 0, sizeof *m);
    m->grid = calloc((size_t)n, sizeof *m->grid);
    if (m->grid == NULL)
        return -1;
    m->rows = n;
    m->cols = n;
    for (int r = 0; r < n; r++) {
        m->grid[r] = malloc((size_t)n + 1);
        if (m->grid[r] == NULL) {
            maze_free(m);
            return -1;
        }
        for (int c = 0; c < n; c++)
            m->grid[r][c] = (r == 0 || c == 0 || r == n - 1 || c == n - 1) ? '*' : ' ';
        m->grid[r][n] = '\0';
    }
    m->grid[1][1] = 'S';
    if (with_exit)
        m->grid[n - 2][n - 2] = 'E';
    m->start.row = 1;
    m->start.col = 1;
    m->open_cells = (n - 2) * (n - 2);
    return 0;
}

static long count_edges(const Maze *m)
{
    long e = 0;
    for (int r = 0; r < m->rows; r++)
        for (int c = 0; c < m->cols; c++)
            if (maze_is_open(m, r, c))
                e += maze_is_open(m, r + 1, c) + maze_is_open(m, r, c + 1);
    return e;
}

/* Repeats the search until at least 0.25 s of CPU time has passed (at least
 * 3 runs) and returns the average milliseconds per run. */
static double time_search(const Maze *m, Algo algo, SearchResult *last)
{
    int reps = 0;
    clock_t t0 = clock(), t1;
    do {
        if (reps > 0)
            search_result_free(last);
        if (search_run(m, algo, 0, last) != 0) {
            fprintf(stderr, "error: out of memory\n");
            exit(1);
        }
        reps++;
        t1 = clock();
    } while (reps < 3 || (double)(t1 - t0) / CLOCKS_PER_SEC < 0.25);
    return 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC / reps;
}

int main(void)
{
    static const int SIZES[] = { 10, 20, 50, 100, 200, 500, 1000 };
    static const char *KIND[] = { "perfect", "open", "no-exit" };

    printf("maze,rows,cols,cells,open_cells,edges,algo,steps,path_len,max_container,ms\n");
    for (int k = 0; k < 3; k++) {
        for (size_t i = 0; i < sizeof SIZES / sizeof SIZES[0]; i++) {
            int n = SIZES[i];
            Maze m;
            int rc = k == 0 ? gen_build(n, n, 1, &m) : open_room(n, k == 1, &m);
            if (rc != 0) {
                fprintf(stderr, "error: could not build %s %dx%d\n", KIND[k], n, n);
                return 1;
            }
            long edges = count_edges(&m);
            for (int a = 0; a < 2; a++) {
                SearchResult r;
                double ms = time_search(&m, a == 0 ? ALGO_BFS : ALGO_DFS, &r);
                printf("%s,%d,%d,%d,%d,%ld,%s,%d,%d,%d,%.4f\n", KIND[k], n, n, n * n,
                       m.open_cells, edges, a == 0 ? "BFS" : "DFS", r.steps, r.path_len,
                       r.max_container, ms);
                search_result_free(&r);
            }
            maze_free(&m);
        }
    }
    return 0;
}
