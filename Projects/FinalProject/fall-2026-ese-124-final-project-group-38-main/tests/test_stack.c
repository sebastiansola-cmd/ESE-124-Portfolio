/* Unit tests for the Stack ADT. Run: make test */
#include <stdio.h>
#include "stack.h"

static int fails = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { fails++; \
    printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)

static Cell C(int r, int c) { Cell x = { r, c }; return x; }

int main(void)
{
    Cell out = { -9, -9 };
    Stack *s = stack_create(2);
    CHECK(s != NULL);
    if (s == NULL) return 1;

    /* empty stack */
    CHECK(stack_is_empty(s));
    CHECK(stack_size(s) == 0);
    CHECK(stack_pop(s, &out) == -1);
    CHECK(stack_peek(s, &out) == -1);
    CHECK(out.row == -9 && out.col == -9);

    /* LIFO order, and growing past the initial capacity */
    for (int i = 0; i < 100; i++)
        CHECK(stack_push(s, C(i, -i)) == 0);
    CHECK(stack_size(s) == 100);
    CHECK(stack_peek(s, &out) == 0 && out.row == 99 && out.col == -99);
    CHECK(stack_size(s) == 100);                /* peek does not remove */
    for (int i = 99; i >= 0; i--) {
        CHECK(stack_pop(s, &out) == 0);
        CHECK(out.row == i && out.col == -i);
    }
    CHECK(stack_is_empty(s));

    /* reuse after emptying */
    CHECK(stack_push(s, C(7, 7)) == 0);
    CHECK(stack_pop(s, &out) == 0 && out.row == 7);

    /* print format: top first */
    printf("  expect: [3, 4], [1, 2]\n  actual: ");
    stack_push(s, C(1, 2));
    stack_push(s, C(3, 4));
    stack_print(s);
    stack_destroy(s);
    stack_destroy(NULL);

    printf("test_stack: %d/%d checks passed\n", checks - fails, checks);
    return fails ? 1 : 0;
}
