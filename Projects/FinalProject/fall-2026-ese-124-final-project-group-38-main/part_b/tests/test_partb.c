#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "maze.h"
#include "queue.h"
#include "search.h"
#include "stack.h"

static int fails = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { fails++; \
    printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)

static Cell C(int r, int c) { Cell x = { r, c }; return x; }

static void capture(void (*print_fn)(const void *), const void *obj, char *buf, size_t cap)
{
    FILE *tmp = tmpfile();
    int saved;
    size_t n;
    buf[0] = '\0';
    if (tmp == NULL)
        return;
    fflush(stdout);
    saved = dup(fileno(stdout));
    dup2(fileno(tmp), fileno(stdout));
    print_fn(obj);
    fflush(stdout);
    dup2(saved, fileno(stdout));
    close(saved);
    rewind(tmp);
    n = fread(buf, 1, cap - 1, tmp);
    buf[n] = '\0';
    fclose(tmp);
}
static void print_q(const void *q) { queue_print((const Queue *)q); }
static void print_s(const void *s) { stack_print((const Stack *)s); }

static void test_queue(void)
{
    char out[256];
    Cell c = { -9, -9 };
    Queue *q = queue_create(0);

    printf("queue\n");
    CHECK(q != NULL);
    if (q == NULL)
        return;
    CHECK(queue_is_empty(q) == 1);
    CHECK(queue_size(q) == 0);
    CHECK(queue_dequeue(q, &c) == -1);
    CHECK(c.row == -9 && c.col == -9);
    capture(print_q, q, out, sizeof out);
    CHECK(strcmp(out, "(empty)\n") == 0);

    for (int i = 0; i < 1000; i++)
        CHECK(queue_enqueue(q, C(i, -i)) == 0);
    CHECK(queue_size(q) == 1000);
    CHECK(queue_is_empty(q) == 0);
    for (int i = 0; i < 1000; i++) {
        CHECK(queue_dequeue(q, &c) == 0);
        CHECK(c.row == i && c.col == -i);
    }
    CHECK(queue_is_empty(q) == 1);

    for (int i = 0; i < 7; i++)
        queue_enqueue(q, C(i, i));
    for (int i = 0; i < 5; i++)
        queue_dequeue(q, &c);
    queue_enqueue(q, C(8, 9));
    CHECK(queue_size(q) == 3);
    capture(print_q, q, out, sizeof out);
    CHECK(strcmp(out, "[5, 5], [6, 6], [8, 9]\n") == 0);
    CHECK(queue_size(q) == 3);

    queue_destroy(q);
    queue_destroy(NULL);
}

static void test_stack(void)
{
    char out[256];
    Cell c = { -9, -9 };
    Stack *s = stack_create(0);

    printf("stack\n");
    CHECK(s != NULL);
    if (s == NULL)
        return;
    CHECK(stack_is_empty(s) == 1);
    CHECK(stack_size(s) == 0);
    CHECK(stack_pop(s, &c) == -1);
    CHECK(stack_peek(s, &c) == -1);
    CHECK(c.row == -9 && c.col == -9);
    capture(print_s, s, out, sizeof out);
    CHECK(strcmp(out, "(empty)\n") == 0);

    for (int i = 0; i < 10000; i++)
        CHECK(stack_push(s, C(i, 2 * i)) == 0);
    CHECK(stack_size(s) == 10000);
    CHECK(stack_peek(s, &c) == 0 && c.row == 9999 && c.col == 19998);
    CHECK(stack_size(s) == 10000);
    for (int i = 9999; i >= 0; i--) {
        CHECK(stack_pop(s, &c) == 0);
        CHECK(c.row == i && c.col == 2 * i);
    }
    CHECK(stack_is_empty(s) == 1);

    stack_push(s, C(1, 2));
    stack_push(s, C(3, 4));
    stack_push(s, C(5, 6));
    capture(print_s, s, out, sizeof out);
    CHECK(strcmp(out, "[5, 6], [3, 4], [1, 2]\n") == 0);
    CHECK(stack_size(s) == 3);

    stack_destroy(s);
    stack_destroy(NULL);
}

static int path_is_valid(const Maze *m, const SearchResult *r)
{
    if (r->path == NULL || r->path_len < 0)
        return 0;
    if (r->path[0].row != m->start.row || r->path[0].col != m->start.col)
        return 0;
    if (r->path[r->path_len].row != r->exit.row || r->path[r->path_len].col != r->exit.col)
        return 0;
    for (int i = 0; i <= r->path_len; i++) {
        if (!maze_is_open(m, r->path[i].row, r->path[i].col))
            return 0;
        if (i > 0 && abs(r->path[i].row - r->path[i - 1].row) + abs(r->path[i].col - r->path[i - 1].col) != 1)
            return 0;
    }
    return 1;
}

static int grids_equal(const Maze *m, char **copy)
{
    for (int r = 0; r < m->rows; r++)
        if (strcmp(m->grid[r], copy[r]) != 0)
            return 0;
    return 1;
}

typedef struct {
    const char *file;
    int rows, cols, open;
    int found, exit_r, exit_c;
    int bfs_steps, bfs_len, bfs_max;
    int dfs_steps, dfs_len, dfs_max;
    int far_r, far_c, far_d;
} Expect;

static void test_public_mazes(void)
{
    static const Expect E[] = {
        { "mazes/m1_small.txt",   7,  9, 26, 1, 1, 8, 21, 16, 2, 25, 16, 3, 5, 8, 20 },
        { "mazes/m2_loops.txt",   7, 11, 32, 1, 1, 9, 18,  9, 3, 18, 17, 4, 5, 9, 13 },
        { "mazes/m3_no_exit.txt", 6,  8, 19, 0, 0, 0, 15, -1, 3, 15, -1, 4, 4, 6,  9 },
        { "mazes/m4_ragged.txt",  5, 10, 17, 1, 2, 9, 17, 12, 2, 13, 12, 3, 2, 9, 12 },
    };
    char err[160];
    Maze m;

    printf("public mazes\n");
    for (size_t i = 0; i < sizeof E / sizeof E[0]; i++) {
        const Expect *e = &E[i];
        SearchResult b, d;
        Cell far;
        int dist;

        CHECK(maze_load(e->file, &m, err, sizeof err) == 0);
        if (m.grid == NULL)
            continue;
        CHECK(m.rows == e->rows && m.cols == e->cols && m.open_cells == e->open);
        CHECK(m.start.row == 1 && m.start.col == 0);

        char **copy = malloc((size_t)m.rows * sizeof *copy);
        for (int r = 0; copy != NULL && r < m.rows; r++) {
            copy[r] = malloc((size_t)m.cols + 1);
            memcpy(copy[r], m.grid[r], (size_t)m.cols + 1);
        }

        CHECK(search_run(&m, ALGO_BFS, 0, &b) == 0);
        CHECK(b.found == e->found);
        CHECK(b.steps == e->bfs_steps && b.path_len == e->bfs_len && b.max_container == e->bfs_max);
        CHECK(search_run(&m, ALGO_DFS, 0, &d) == 0);
        CHECK(d.found == e->found);
        CHECK(d.steps == e->dfs_steps && d.path_len == e->dfs_len && d.max_container == e->dfs_max);
        if (e->found) {
            CHECK(b.exit.row == e->exit_r && b.exit.col == e->exit_c);
            CHECK(d.exit.row == e->exit_r && d.exit.col == e->exit_c);
            CHECK(path_is_valid(&m, &b));
            CHECK(path_is_valid(&m, &d));
            CHECK(b.path_len <= d.path_len);
        } else {
            CHECK(b.path == NULL && d.path == NULL);
        }
        CHECK(search_farthest(&m, &far, &dist) == 0);
        CHECK(far.row == e->far_r && far.col == e->far_c && dist == e->far_d);
        CHECK(copy != NULL && grids_equal(&m, copy));

        search_result_free(&b);
        search_result_free(&d);
        for (int r = 0; copy != NULL && r < m.rows; r++)
            free(copy[r]);
        free(copy);
        maze_free(&m);
    }

    CHECK(maze_load("mazes/m5_bad.txt", &m, err, sizeof err) == -1);
    CHECK(strstr(err, "exactly one 'S'") != NULL);
    CHECK(m.grid == NULL);
    maze_free(&m);
    CHECK(maze_load("mazes/does_not_exist.txt", &m, err, sizeof err) == -1);
    maze_free(&m);
}

int main(void)
{
    test_queue();
    test_stack();
    test_public_mazes();
    printf("test_partb: %d/%d checks passed\n", checks - fails, checks);
    return fails ? 1 : 0;
}
