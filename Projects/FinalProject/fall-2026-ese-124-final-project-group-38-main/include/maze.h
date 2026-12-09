#ifndef MAZE_H
#define MAZE_H

#include <stddef.h>
#include "cell.h"

#define MAZE_MAX_DIM 1000   /* Part A needs only 100; larger mazes are for Part B */

typedef struct {
    int    rows;
    int    cols;
    char **grid;        /* grid[r][c] is one of '*', ' ', 'S', 'E', '1'..'9' */
    Cell   start;       /* position of 'S' */
    int    open_cells;  /* every cell that is not '*' */
} Maze;

/* Loads and validates a maze file (format in the handout, section A1).
 * Returns 0 on success. On failure returns -1, writes a one-line reason
 * into err, and leaves m safe to pass to maze_free. */
int  maze_load(const char *path, Maze *m, char *err, size_t errlen);
void maze_free(Maze *m);

int  maze_in_bounds(const Maze *m, int r, int c);
int  maze_is_open(const Maze *m, int r, int c);   /* in bounds and not a wall */
int  maze_is_exit(const Maze *m, int r, int c);   /* in bounds and 'E' */

#endif
