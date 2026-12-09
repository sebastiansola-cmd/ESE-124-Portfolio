#ifndef TERM_H
#define TERM_H

/* Portable keyboard + screen helpers for play mode (Windows, macOS, Linux). */

enum { KEY_NONE = 0, KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_QUIT, KEY_OTHER };

void term_init(void);               /* raw mode: no echo, no line buffering */
void term_restore(void);            /* undo term_init; safe to call twice */
int  term_read_key(int timeout_ms); /* waits at most timeout_ms; KEY_NONE if no key */
void term_clear(void);              /* clear screen, cursor to top-left */
int  term_map_char(int ch);         /* 'w','a','s','d','q' (any case) -> KEY_* */

#endif
