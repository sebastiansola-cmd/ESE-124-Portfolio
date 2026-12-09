/* Queue ADT.
 * TODO: pick a representation (circular array or linked list), explain the
 * choice in README.md, and implement every function in include/queue.h.
 * Rules: no library containers. The tests in tests/test_queue.c must pass
 * (run `make test`), including when you enqueue more than `capacity` items. */
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

struct Queue {
    Cell *items;
    int   capacity;
    int   head;
    int   count;
};

Queue *queue_create(int capacity)
{
    (void)capacity;
    Queue *q = malloc(sizeof *q);
    if (q == NULL)
        return NULL;       /* TODO */
    if (capacity < 1)
        capacity = 1;
    q->items = malloc((size_t)capacity * sizeof *q->items);
    if (q->items == NULL) {
        free(q);
        return NULL;
    }
    q->capacity = capacity;
    q->head = 0;
    q->count = 0;
    return q;
}

void queue_destroy(Queue *q)
{
    (void)q;           /* TODO: free everything; must accept NULL */
    if (q == NULL)
        return;
    free(q->items);
    free(q);
}

int queue_enqueue(Queue *q, Cell c)
{
    (void)q; (void)c;
    if (q->count == q->capacity) {
        int cap = q->capacity * 2;
        Cell *items = malloc((size_t)cap * sizeof *items);
        if (items == NULL)
            return -1;         /* TODO */
        for (int i = 0; i < q->count; i++)
            items[i] = q->items[(q->head + i) % q->capacity];
        free(q->items);
        q->items = items;
        q->capacity = cap;
        q->head = 0;
    }
    q->items[(q->head + q->count) % q->capacity] = c;
    q->count++;
    return 0;
}

int queue_dequeue(Queue *q, Cell *out)
{
    (void)q; (void)out;
    if (q->count == 0)
        return -1;         /* TODO: leave *out untouched when the queue is empty */
    *out = q->items[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->count--;
    return 0;
}

int queue_is_empty(const Queue *q)
{
    (void)q;
    /* TODO */
    return q->count == 0;
}

int queue_size(const Queue *q)
{
    (void)q;
    /* TODO */
    return q->count;
}

void queue_print(const Queue *q)
{
    (void)q;
    /* TODO: front to back on one line, exactly like:  [1, 2], [3, 4]
     * then a newline. An empty queue prints:  (empty)                   */
    if (q->count == 0) {
        printf("(empty)\n");
        return;
    }
    for (int i = 0; i < q->count; i++) {
        Cell c = q->items[(q->head + i) % q->capacity];
        printf("%s[%d, %d]", i > 0 ? ", " : "", c.row, c.col);
    }
    printf("\n");
}
