/* Maze file loader and cell queries. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "maze.h"

/* GIVEN. Reads one line into buf (at most cap chars; buf must hold cap + 1).
 * Strips '\r' and '\n' so Windows (CRLF) files load the same as Mac/Linux.
 * Returns the length, or -1 at end of file. Sets *too_long if the line had
 * more than cap characters. */
static int read_line(FILE *f, char *buf, int cap, int *too_long)
{
    int ch, n = 0;
    *too_long = 0;
    ch = getc(f);
    if (ch == EOF)
        return -1;
    while (ch != EOF && ch != '\n') {
        if (ch != '\r') {
            if (n < cap)
                buf[n++] = (char)ch;
            else
                *too_long = 1;
        }
        ch = getc(f);
    }
    buf[n] = '\0';
    return n;
}

/* GIVEN. 1 if ch may appear in a maze row. */
static int valid_char(char ch)
{
    return ch == '*' || ch == ' ' || ch == 'S' || ch == 'E' || (ch >= '1' && ch <= '9');
}

int maze_load(const char *path, Maze *m, char *err, size_t errlen)
{
    char buf[MAZE_MAX_DIM + 1];
    char extra;
    int too_long, rows, cols, starts = 0, exits = 0;

    memset(m, 0, sizeof *m);
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        snprintf(err, errlen, "cannot open %s", path);
        return -1;
    }
    if (read_line(f, buf, 63, &too_long) < 0 || too_long
        || sscanf(buf, "%d %d %c", &rows, &cols, &extra) != 2
        || rows < 1 || rows > MAZE_MAX_DIM || cols < 1 || cols > MAZE_MAX_DIM) {
        snprintf(err, errlen, "bad header: expected ROWS COLS, each 1..%d", MAZE_MAX_DIM);
        fclose(f);
        return -1;
    }

    m->grid = calloc((size_t)rows, sizeof *m->grid);
    if (m->grid == NULL) {
        snprintf(err, errlen, "out of memory");
        fclose(f);
        return -1;
    }
    m->rows = rows;
    m->cols = cols;

    for (int r = 0; r < rows; r++) {
        int n = read_line(f, buf, cols, &too_long);
        if (n < 0) {
            snprintf(err, errlen, "expected %d rows, found %d", rows, r);
            goto fail;
        }
        if (too_long) {
            snprintf(err, errlen, "row %d is longer than %d columns", r, cols);
            goto fail;
        }
        m->grid[r] = malloc((size_t)cols + 1);
        if (m->grid[r] == NULL) {
            snprintf(err, errlen, "out of memory");
            goto fail;
        }
        for (int c = 0; c < cols; c++) {
            char ch = c < n ? buf[c] : '*';
            if (!valid_char(ch)) {
                snprintf(err, errlen, "invalid character '%c' at (%d, %d)", ch, r, c);
                goto fail;
            }
            m->grid[r][c] = ch;
            if (ch == 'S') {
                starts++;
                m->start.row = r;
                m->start.col = c;
            } else if (ch == 'E') {
                exits++;
            }
            if (ch != '*')
                m->open_cells++;
        }
        m->grid[r][cols] = '\0';
    }

    if (starts != 1) {
        snprintf(err, errlen, "maze must have exactly one 'S' (found %d)", starts);
        goto fail;
    }
    if (exits < 1) {
        snprintf(err, errlen, "maze must have at least one 'E'");
        goto fail;
    }
    fclose(f);
    return 0;

fail:
    fclose(f);
    maze_free(m);
    return -1;
}

void maze_free(Maze *m)
{
    if (m->grid != NULL) {
        for (int r = 0; r < m->rows; r++)
            free(m->grid[r]);
        free(m->grid);
    }
    memset(m, 0, sizeof *m);
}

int maze_in_bounds(const Maze *m, int r, int c)
{
    return r >= 0 && r < m->rows && c >= 0 && c < m->cols;
}

int maze_is_open(const Maze *m, int r, int c)
{
    return maze_in_bounds(m, r, c) && m->grid[r][c] != '*';
}

int maze_is_exit(const Maze *m, int r, int c)
{
    return maze_in_bounds(m, r, c) && m->grid[r][c] == 'E';
}
