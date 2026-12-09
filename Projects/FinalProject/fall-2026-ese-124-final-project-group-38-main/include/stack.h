#ifndef STACK_H
#define STACK_H

#include "cell.h"

/* LIFO stack of Cells. The struct is opaque: use only these functions. */
typedef struct Stack Stack;

Stack *stack_create(int capacity);          /* NULL if out of memory */
void   stack_destroy(Stack *s);              /* safe to call with NULL */
int    stack_push(Stack *s, Cell c);         /* 0 ok, -1 out of memory */
int    stack_pop(Stack *s, Cell *out);       /* 0 ok, -1 empty */
int    stack_peek(const Stack *s, Cell *out);/* 0 ok, -1 empty */
int    stack_is_empty(const Stack *s);       /* 1 if empty, else 0 */
int    stack_size(const Stack *s);
/* Prints top to bottom on one line: "[r, c], [r, c]\n", or "(empty)\n". */
void   stack_print(const Stack *s);

#endif
