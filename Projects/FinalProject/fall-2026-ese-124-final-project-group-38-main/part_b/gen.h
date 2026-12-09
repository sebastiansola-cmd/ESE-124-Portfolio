#ifndef GEN_H
#define GEN_H

#include "maze.h"

/* Part B, P1: perfect-maze generator (randomized DFS on the Part A Stack).
 * Builds a ROWS x COLS maze (each 5..MAZE_MAX_DIM). Rooms sit on odd
 * (row, col); S is the top-left room and E the bottom-right room. The same
 * seed gives the same maze on every platform. Returns 0, or -1 on a bad size
 * or out of memory. Free the result with maze_free. */
int gen_build(int rows, int cols, unsigned int seed, Maze *m);

/* "maze gen ROWS COLS SEED": prints the maze in the handout A1 file format. */
int gen_main(int argc, char **argv);

#endif
