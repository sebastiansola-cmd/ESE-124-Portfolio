#ifndef QUEUE_H
#define QUEUE_H

#include "cell.h"

/* FIFO queue of Cells. The struct is opaque: use only these functions. */
typedef struct Queue Queue;

Queue *queue_create(int capacity);          /* NULL if out of memory */
void   queue_destroy(Queue *q);              /* safe to call with NULL */
int    queue_enqueue(Queue *q, Cell c);      /* 0 ok, -1 out of memory */
int    queue_dequeue(Queue *q, Cell *out);   /* 0 ok, -1 empty */
int    queue_is_empty(const Queue *q);       /* 1 if empty, else 0 */
int    queue_size(const Queue *q);
/* Prints front to back on one line: "[r, c], [r, c]\n", or "(empty)\n". */
void   queue_print(const Queue *q);

#endif
