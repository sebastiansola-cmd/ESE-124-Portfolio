/* Command-line front end. Output formats here are what the grader checks:
 * do not change them. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "maze.h"
#include "search.h"
#include "gen.h"

static void usage(void)
{
    fprintf(stderr,
        "usage: maze bfs|dfs <file> [--trace]\n"
        "       maze compare <file>\n"
        "       maze play <file> [--start R,C] [--seed N] [--time SEC] [--keys MOVES]\n");
}

static void print_header(const char *path, const Maze *m)
{
    printf("maze: %s (%d x %d, %d open cells)\n", path, m->rows, m->cols, m->open_cells);
}

static void print_result(const char *name, const Maze *m, const SearchResult *r)
{
    printf("algo: %s\n", name);
    printf("start: (%d, %d)\n", m->start.row, m->start.col);
    if (r->found)
        printf("result: exit reached at (%d, %d)\n", r->exit.row, r->exit.col);
    else
        printf("result: no path to an exit\n");
    printf("path_len: %d\n", r->path_len);
    printf("path: ");
    if (r->path == NULL) {
        printf("none\n");
    } else {
        for (int i = 0; i <= r->path_len; i++)
            printf("%s(%d, %d)", i ? " -> " : "", r->path[i].row, r->path[i].col);
        printf("\n");
    }
    printf("steps: %d\n", r->steps);
    printf("max_container: %d\n", r->max_container);
}

static int run_one(const char *path, const Maze *m, Algo algo, int trace)
{
    SearchResult r;
    print_header(path, m);
    if (trace)
        printf("\n");
    if (search_run(m, algo, trace, &r) != 0) {
        fprintf(stderr, "error: out of memory\n");
        return 1;
    }
    print_result(algo == ALGO_BFS ? "BFS" : "DFS", m, &r);
    if (algo == ALGO_BFS) {
        Cell far;
        int dist;
        if (search_farthest(m, &far, &dist) != 0) {
            search_result_free(&r);
            fprintf(stderr, "error: out of memory\n");
            return 1;
        }
        printf("farthest: (%d, %d) at distance %d\n", far.row, far.col, dist);
    }
    search_result_free(&r);
    return 0;
}

static int run_compare(const char *path, const Maze *m)
{
    SearchResult b, d;
    if (search_run(m, ALGO_BFS, 0, &b) != 0)
        return 1;
    if (search_run(m, ALGO_DFS, 0, &d) != 0) {
        search_result_free(&b);
        return 1;
    }
    print_header(path, m);
    printf("algo  steps  path_len  max_container  reached_exit\n");
    printf("%-6s%-7d%-10d%-15d%s\n", "BFS", b.steps, b.path_len, b.max_container, b.found ? "yes" : "no");
    printf("%-6s%-7d%-10d%-15d%s\n", "DFS", d.steps, d.path_len, d.max_container, d.found ? "yes" : "no");
    search_result_free(&b);
    search_result_free(&d);
    return 0;
}

int main(int argc, char **argv)
{
    char err[160];
    Maze m;
    int rc;

    if (argc >= 2 && strcmp(argv[1], "gen") == 0)
        return gen_main(argc, argv);
    
    if (argc < 3) {
        usage();
        return 2;
    }
    const char *mode = argv[1], *path = argv[2];
    int is_bfs = strcmp(mode, "bfs") == 0, is_dfs = strcmp(mode, "dfs") == 0;
    int is_cmp = strcmp(mode, "compare") == 0, is_play = strcmp(mode, "play") == 0;
    if (!is_bfs && !is_dfs && !is_cmp && !is_play) {
        usage();
        return 2;
    }

    int trace = 0;
    GameOptions opt = { 0, { 0, 0 }, NULL, 0, 0, 60 };
    for (int i = 3; i < argc; i++) {
        if ((is_bfs || is_dfs) && strcmp(argv[i], "--trace") == 0) {
            trace = 1;
        } else if (is_play && strcmp(argv[i], "--start") == 0 && i + 1 < argc &&
                   sscanf(argv[i + 1], "%d,%d", &opt.start.row, &opt.start.col) == 2) {
            opt.has_start = 1;
            i++;
        } else if (is_play && strcmp(argv[i], "--seed") == 0 && i + 1 < argc) {
            opt.has_seed = 1;
            opt.seed = (unsigned int)strtoul(argv[++i], NULL, 10);
        } else if (is_play && strcmp(argv[i], "--time") == 0 && i + 1 < argc) {
            opt.time_limit = atoi(argv[++i]);
        } else if (is_play && strcmp(argv[i], "--keys") == 0 && i + 1 < argc) {
            opt.keys = argv[++i];
        } else {
            usage();
            return 2;
        }
    }

    if (maze_load(path, &m, err, sizeof err) != 0) {
        fprintf(stderr, "error: %s\n", err);
        return 1;
    }
    if (is_play)
        rc = game_play(&m, &opt);
    else if (is_cmp)
        rc = run_compare(path, &m);
    else
        rc = run_one(path, &m, is_bfs ? ALGO_BFS : ALGO_DFS, trace);
    maze_free(&m);
    return rc;
}
