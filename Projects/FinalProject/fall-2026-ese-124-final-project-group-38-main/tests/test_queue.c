/* Unit tests for the Queue ADT. Run: make test */
#include <stdio.h>
#include "queue.h"

static int fails = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { fails++; \
    printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)

static Cell C(int r, int c) { Cell x = { r, c }; return x; }

int main(void)
{
    Cell out = { -9, -9 };
    Queue *q = queue_create(2);
    CHECK(q != NULL);
    if (q == NULL) return 1;

    /* empty queue */
    CHECK(queue_is_empty(q));
    CHECK(queue_size(q) == 0);
    CHECK(queue_dequeue(q, &out) == -1);
    CHECK(out.row == -9 && out.col == -9);     /* out untouched on failure */

    /* FIFO order, and growing past the initial capacity */
    for (int i = 0; i < 5; i++)
        CHECK(queue_enqueue(q, C(i, 10 + i)) == 0);
    CHECK(queue_size(q) == 5);
    CHECK(!queue_is_empty(q));
    for (int i = 0; i < 5; i++) {
        CHECK(queue_dequeue(q, &out) == 0);
        CHECK(out.row == i && out.col == 10 + i);
    }
    CHECK(queue_is_empty(q));

    /* wrap-around: interleave so head moves past the end of the array */
    int next_in = 0, next_out = 0;
    for (int round = 0; round < 50; round++) {
        CHECK(queue_enqueue(q, C(next_in, 0)) == 0); next_in++;
        CHECK(queue_enqueue(q, C(next_in, 0)) == 0); next_in++;
        CHECK(queue_dequeue(q, &out) == 0);
        CHECK(out.row == next_out); next_out++;
    }
    CHECK(queue_size(q) == next_in - next_out);
    while (queue_dequeue(q, &out) == 0) {
        CHECK(out.row == next_out); next_out++;
    }
    CHECK(next_out == next_in);

    /* print format */
    printf("  expect: [1, 2], [3, 4]\n  actual: ");
    queue_enqueue(q, C(1, 2));
    queue_enqueue(q, C(3, 4));
    queue_print(q);
    queue_destroy(q);
    queue_destroy(NULL);                        /* must not crash */

    printf("test_queue: %d/%d checks passed\n", checks - fails, checks);
    return fails ? 1 : 0;
}
