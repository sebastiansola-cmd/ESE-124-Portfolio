#ifndef GAME_H
#define GAME_H

#include "maze.h"

typedef struct {
    int          has_start;   /* 1: use start instead of a random cell */
    Cell         start;
    const char  *keys;        /* non-NULL: scripted moves, no terminal, no timer */
    int          has_seed;
    unsigned int seed;
    int          time_limit;  /* seconds, 60 by default */
} GameOptions;

/* Runs play mode. Returns 0 on success, 1 on a bad option. */
int game_play(const Maze *m, const GameOptions *opt);

#endif
