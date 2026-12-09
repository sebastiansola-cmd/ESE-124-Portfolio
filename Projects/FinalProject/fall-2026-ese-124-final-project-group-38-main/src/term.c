/* Platform layer for play mode:
 *  - each key is read once per loop
 *  - reads time out, so the 60 s limit is enforced without a key press
 *  - Windows arrow keys arrive as a 0/224 prefix byte, then 72/80/75/77
 *  - macOS/Linux arrow keys arrive as ESC [ A/B/C/D
 *  - the ANSI clear sequence uses \033, which works on both systems */
#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include "term.h"

int term_map_char(int ch)
{
    switch (ch) {
    case 'w': case 'W': return KEY_UP;
    case 's': case 'S': return KEY_DOWN;
    case 'a': case 'A': return KEY_LEFT;
    case 'd': case 'D': return KEY_RIGHT;
    case 'q': case 'Q': return KEY_QUIT;
    default:            return KEY_OTHER;
    }
}

void term_clear(void)
{
    printf("\033[H\033[2J");
    fflush(stdout);
}

#if defined(_WIN32)
#include <conio.h>
#include <windows.h>

void term_init(void)
{
    /* Turn on ANSI escape codes in older Windows consoles. */
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | 0x0004 /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */);
}

void term_restore(void) { }

int term_read_key(int timeout_ms)
{
    DWORD t0 = GetTickCount();
    while (!_kbhit()) {
        if ((int)(GetTickCount() - t0) >= timeout_ms)
            return KEY_NONE;
        Sleep(10);
    }
    int ch = _getch();
    if (ch == 0 || ch == 224) {           /* arrow / function key prefix */
        switch (_getch()) {
        case 72: return KEY_UP;
        case 80: return KEY_DOWN;
        case 75: return KEY_LEFT;
        case 77: return KEY_RIGHT;
        default: return KEY_OTHER;
        }
    }
    return term_map_char(ch);
}

#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

static struct termios saved;
static int raw_on = 0;

void term_init(void)
{
    struct termios t;
    if (raw_on || tcgetattr(STDIN_FILENO, &saved) != 0)
        return;
    t = saved;
    t.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
    t.c_cc[VMIN] = 1;
    t.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &t) == 0)
        raw_on = 1;
}

void term_restore(void)
{
    if (raw_on) {
        tcsetattr(STDIN_FILENO, TCSANOW, &saved);
        raw_on = 0;
    }
}

static int byte_ready(int timeout_ms)
{
    fd_set set;
    struct timeval tv;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    return select(STDIN_FILENO + 1, &set, NULL, NULL, &tv) > 0;
}

int term_read_key(int timeout_ms)
{
    unsigned char ch, a, b;
    if (!byte_ready(timeout_ms))
        return KEY_NONE;
    if (read(STDIN_FILENO, &ch, 1) != 1)
        return KEY_QUIT;                       /* stdin closed */
    if (ch == 27) {                            /* ESC [ A/B/C/D */
        if (byte_ready(30) && read(STDIN_FILENO, &a, 1) == 1 && a == '[' &&
            byte_ready(30) && read(STDIN_FILENO, &b, 1) == 1) {
            switch (b) {
            case 'A': return KEY_UP;
            case 'B': return KEY_DOWN;
            case 'C': return KEY_RIGHT;
            case 'D': return KEY_LEFT;
            }
        }
        return KEY_OTHER;
    }
    return term_map_char(ch);
}
#endif
