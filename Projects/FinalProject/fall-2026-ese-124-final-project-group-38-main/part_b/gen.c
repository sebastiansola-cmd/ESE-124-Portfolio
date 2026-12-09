/* Part B, P1: perfect-maze generator (recursive backtracker on the Part A Stack). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gen.h"
#include "stack.h"

/* xorshift32: same numbers on every OS, unlike rand(). */
static uint32_t next_random(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

int gen_build(int rows, int cols, unsigned int seed, Maze *m)
{
    static const int DR[4] = { -2, 0, 2, 0 };
    static const int DC[4] = { 0, 2, 0, -2 };
    uint32_t state = (uint32_t)seed ^ 0x9E3779B9u;
    Stack *s = NULL;
    Cell cur;

    memset(m, 0, sizeof *m);
    if (rows < 5 || cols < 5 || rows > MAZE_MAX_DIM || cols > MAZE_MAX_DIM)
        return -1;
    if (state == 0)
        state = 1;

    m->grid = calloc((size_t)rows, sizeof *m->grid);
    if (m->grid == NULL)
        return -1;
    m->rows = rows;
    m->cols = cols;
    for (int r = 0; r < rows; r++) {
        m->grid[r] = malloc((size_t)cols + 1);
        if (m->grid[r] == NULL)
            goto fail;
        memset(m->grid[r], '*', (size_t)cols);
        m->grid[r][cols] = '\0';
    }

    s = stack_create(64);
    if (s == NULL)
        goto fail;
    Cell start = { 1, 1 };
    m->grid[1][1] = ' ';
    if (stack_push(s, start) != 0)
        goto fail;

    while (stack_peek(s, &cur) == 0) {
        int options[4], n = 0;
        for (int d = 0; d < 4; d++) {
            int nr = cur.row + DR[d], nc = cur.col + DC[d];
            if (nr > 0 && nr < rows - 1 && nc > 0 && nc < cols - 1 && m->grid[nr][nc] == '*')
                options[n++] = d;
        }
        if (n == 0) {
            stack_pop(s, &cur);
            continue;
        }
        int d = options[next_random(&state) % (uint32_t)n];
        Cell next = { cur.row + DR[d], cur.col + DC[d] };
        m->grid[cur.row + DR[d] / 2][cur.col + DC[d] / 2] = ' ';
        m->grid[next.row][next.col] = ' ';
        if (stack_push(s, next) != 0)
            goto fail;
    }
    stack_destroy(s);

    int er = rows % 2 == 1 ? rows - 2 : rows - 3;
    int ec = cols % 2 == 1 ? cols - 2 : cols - 3;
    m->grid[1][1] = 'S';
    m->grid[er][ec] = 'E';
    m->start = start;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (m->grid[r][c] != '*')
                m->open_cells++;
    return 0;

fail:
    stack_destroy(s);
    maze_free(m);
    return -1;
}

int gen_main(int argc, char **argv)
{
    Maze m;
    int rows, cols;
    unsigned int seed;
    char extra;

    if (argc != 5 || sscanf(argv[2], "%d%c", &rows, &extra) != 1
        || sscanf(argv[3], "%d%c", &cols, &extra) != 1
        || sscanf(argv[4], "%u%c", &seed, &extra) != 1
        || rows < 5 || cols < 5 || rows > MAZE_MAX_DIM || cols > MAZE_MAX_DIM) {
        fprintf(stderr, "usage: maze gen ROWS COLS SEED   (ROWS and COLS 5..%d)\n", MAZE_MAX_DIM);
        return 2;
    }
    if (gen_build(rows, cols, seed, &m) != 0) {
        fprintf(stderr, "error: out of memory\n");
        return 1;
    }
    printf("%d %d\n", rows, cols);
    for (int r = 0; r < rows; r++)
        puts(m.grid[r]);
    maze_free(&m);
    return 0;
}
