/* BFS (Queue) and iterative DFS (Stack) on a grid maze. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "search.h"
#include "stack.h"

/* Neighbor order is fixed by the handout: Up, Right, Down, Left. */
static const int DR[4] = { -1, 0, 1, 0 };
static const int DC[4] = { 0, 1, 0, -1 };

/* GIVEN. Prints one --trace block. Call it once per step, AFTER you have
 * added the current cell's neighbors (and before you stop at an exit).
 * visited is a rows*cols array indexed [r * cols + c]; pass the container
 * you are using and NULL for the other one. */
static void trace_step(const Maze *m, const unsigned char *visited, Cell cur,
                       int step, Algo algo, const Queue *q, const Stack *s)
{
    printf("Step #%d\n", step);
    if (algo == ALGO_BFS) {
        printf("Queue: ");
        queue_print(q);
    } else {
        printf("Stack: ");
        stack_print(s);
    }
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            char ch = m->grid[r][c];
            if (r == cur.row && c == cur.col)
                ch = 'X';
            else if (ch == ' ' && visited[r * m->cols + c])
                ch = 'o';
            putchar(ch);
        }
        putchar('\n');
    }
    putchar('\n');
}

int search_run(const Maze *m, Algo algo, int trace, SearchResult *res)
{
    int n = m->rows * m->cols;
    unsigned char *visited = calloc((size_t)n, 1);
    int *parent = malloc((size_t)n * sizeof *parent);
    Queue *q = algo == ALGO_BFS ? queue_create(64) : NULL;
    Stack *s = algo == ALGO_DFS ? stack_create(64) : NULL;
    int rc = -1;
    Cell cur;

    memset(res, 0, sizeof *res);
    res->path_len = -1;
    if (visited == NULL || parent == NULL || (q == NULL && s == NULL))
        goto done;
    for (int i = 0; i < n; i++)
        parent[i] = -1;

    visited[m->start.row * m->cols + m->start.col] = 1;
    if ((q != NULL ? queue_enqueue(q, m->start) : stack_push(s, m->start)) != 0)
        goto done;
    res->max_container = 1;

    while ((q != NULL ? queue_dequeue(q, &cur) : stack_pop(s, &cur)) == 0) {
        int at_exit = maze_is_exit(m, cur.row, cur.col);
        res->steps++;
        if (!at_exit) {
            for (int d = 0; d < 4; d++) {
                int nr = cur.row + DR[d], nc = cur.col + DC[d];
                if (!maze_is_open(m, nr, nc) || visited[nr * m->cols + nc])
                    continue;
                Cell next = { nr, nc };
                visited[nr * m->cols + nc] = 1;
                parent[nr * m->cols + nc] = cur.row * m->cols + cur.col;
                if ((q != NULL ? queue_enqueue(q, next) : stack_push(s, next)) != 0)
                    goto done;
                int size = q != NULL ? queue_size(q) : stack_size(s);
                if (size > res->max_container)
                    res->max_container = size;
            }
        }
        if (trace)
            trace_step(m, visited, cur, res->steps, algo, q, s);
        if (at_exit) {
            res->found = 1;
            res->exit = cur;
            break;
        }
    }

    if (res->found) {
        int end = res->exit.row * m->cols + res->exit.col;
        int len = 0;
        for (int i = end; parent[i] != -1; i = parent[i])
            len++;
        res->path = malloc((size_t)(len + 1) * sizeof *res->path);
        if (res->path == NULL)
            goto done;
        for (int k = len, i = end; k >= 0; k--, i = parent[i]) {
            res->path[k].row = i / m->cols;
            res->path[k].col = i % m->cols;
        }
        res->path_len = len;
    }
    rc = 0;

done:
    free(visited);
    free(parent);
    queue_destroy(q);
    stack_destroy(s);
    return rc;
}

void search_result_free(SearchResult *res)
{
    free(res->path);
    res->path = NULL;
}

int search_farthest(const Maze *m, Cell *far, int *dist)
{
    int n = m->rows * m->cols;
    int *d = malloc((size_t)n * sizeof *d);
    Queue *q = queue_create(64);
    int rc = -1;
    Cell cur;

    *far = m->start;
    *dist = 0;
    if (d == NULL || q == NULL)
        goto done;
    for (int i = 0; i < n; i++)
        d[i] = -1;

    d[m->start.row * m->cols + m->start.col] = 0;
    if (queue_enqueue(q, m->start) != 0)
        goto done;
    while (queue_dequeue(q, &cur) == 0) {
        int cd = d[cur.row * m->cols + cur.col];
        if (cd > *dist) {
            *dist = cd;
            *far = cur;
        }
        for (int k = 0; k < 4; k++) {
            int nr = cur.row + DR[k], nc = cur.col + DC[k];
            if (!maze_is_open(m, nr, nc) || d[nr * m->cols + nc] != -1)
                continue;
            Cell next = { nr, nc };
            d[nr * m->cols + nc] = cd + 1;
            if (queue_enqueue(q, next) != 0)
                goto done;
        }
    }
    rc = 0;

done:
    free(d);
    queue_destroy(q);
    return rc;
}
