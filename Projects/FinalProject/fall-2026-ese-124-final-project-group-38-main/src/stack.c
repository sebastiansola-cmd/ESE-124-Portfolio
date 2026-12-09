/* Stack ADT. */
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

struct Stack {
    Cell *items;
    int   capacity;
    int   top;
};

Stack *stack_create(int capacity)
{
    Stack *s = malloc(sizeof *s);
    if (s == NULL)
        return NULL;
    if (capacity < 1)
        capacity = 1;
    s->items = malloc((size_t)capacity * sizeof *s->items);
    if (s->items == NULL) {
        free(s);
        return NULL;
    }
    s->capacity = capacity;
    s->top = 0;
    return s;
}

void stack_destroy(Stack *s)
{
    if (s == NULL)
        return;
    free(s->items);
    free(s);
}

int stack_push(Stack *s, Cell c)
{
    if (s->top == s->capacity) {
        int cap = s->capacity * 2;
        Cell *items = realloc(s->items, (size_t)cap * sizeof *items);
        if (items == NULL)
            return -1;
        s->items = items;
        s->capacity = cap;
    }
    s->items[s->top] = c;
    s->top++;
    return 0;
}

int stack_pop(Stack *s, Cell *out)
{
    if (s->top == 0)
        return -1;
    s->top--;
    *out = s->items[s->top];
    return 0;
}

int stack_peek(const Stack *s, Cell *out)
{
    if (s->top == 0)
        return -1;
    *out = s->items[s->top - 1];
    return 0;
}

int stack_is_empty(const Stack *s)
{
    return s->top == 0;
}

int stack_size(const Stack *s)
{
    return s->top;
}

void stack_print(const Stack *s)
{
    if (s->top == 0) {
        printf("(empty)\n");
        return;
    }
    for (int i = s->top - 1; i >= 0; i--)
        printf("%s[%d, %d]", i < s->top - 1 ? ", " : "", s->items[i].row, s->items[i].col);
    printf("\n");
}
