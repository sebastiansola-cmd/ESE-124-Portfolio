#ifndef SEARCH_H
#define SEARCH_H

#include "maze.h"

typedef enum { ALGO_BFS, ALGO_DFS } Algo;

typedef struct {
    int   found;          /* 1 if an exit was reached */
    Cell  exit;           /* the exit reached (valid when found) */
    int   path_len;       /* number of moves from S to exit, -1 if none */
    Cell *path;           /* path_len + 1 cells, S first; NULL if none */
    int   steps;          /* one step = one dequeue (BFS) or one pop (DFS) */
    int   max_container;  /* largest size the queue or stack reached */
} SearchResult;

/* Runs BFS (Queue) or iterative DFS (Stack) from m->start and stops at the
 * first exit removed from the container. Rules (handout A4):
 *   - neighbor order Up, Right, Down, Left
 *   - a cell is marked visited when it is enqueued / pushed
 *   - the maze is never modified
 * With trace != 0, prints one block per step to stdout.
 * Returns 0 on success, -1 if out of memory. */
int  search_run(const Maze *m, Algo algo, int trace, SearchResult *res);
void search_result_free(SearchResult *res);

/* Full BFS from m->start (exits are ordinary open cells here). Reports the
 * first cell, in BFS order, with the largest distance from S.
 * Returns 0 on success, -1 if out of memory. */
int  search_farthest(const Maze *m, Cell *far, int *dist);

#endif
