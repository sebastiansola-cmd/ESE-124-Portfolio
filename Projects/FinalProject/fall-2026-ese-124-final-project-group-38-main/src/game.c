/* Play mode: move with arrows or WASD, collect points, reach E in 60 s. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"
#include "term.h"

typedef struct {
    int    rows, cols;
    char **grid;     /* private copy: erase collected points here, not in Maze */
    Cell   pos;
    int    score;
    int    moves;
    int    at_exit;
} Game;

static Cell random_start(const Maze *m)
{
    Cell cell = m->start;
    int count = 0;
    for (int r = 0; r < m->rows; r++)
        for (int c = 0; c < m->cols; c++)
            if (m->grid[r][c] == ' ')
                count++;
    if (count == 0)
        return cell;

    int pick = rand() % count;
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            if (m->grid[r][c] == ' ' && pick-- == 0) {
                cell.row = r;
                cell.col = c;
                return cell;
            }
        }
    }
    return cell;
}

static void apply_key(Game *g, int key)
{
    int r = g->pos.row, c = g->pos.col;
    switch (key) {
    case KEY_UP:    r--; break;
    case KEY_DOWN:  r++; break;
    case KEY_LEFT:  c--; break;
    case KEY_RIGHT: c++; break;
    default:        return;
    }
    if (r < 0 || r >= g->rows || c < 0 || c >= g->cols || g->grid[r][c] == '*')
        return;

    g->pos.row = r;
    g->pos.col = c;
    g->moves++;
    char ch = g->grid[r][c];
    if (ch >= '1' && ch <= '9') {
        g->score += ch - '0';
        g->grid[r][c] = ' ';
    } else if (ch == 'E') {
        g->at_exit = 1;
    }
}

/* GIVEN. Draws the board with 'X' at the player. */
static void render(const Game *g, int secs_left)
{
    term_clear();
    for (int r = 0; r < g->rows; r++) {
        for (int c = 0; c < g->cols; c++)
            putchar(r == g->pos.row && c == g->pos.col ? 'X' : g->grid[r][c]);
        putchar('\n');
    }
    printf("\nScore: %d   Time left: %2ds   (arrows/WASD move, q quits)\n", g->score, secs_left);
    fflush(stdout);
}

int game_play(const Maze *m, const GameOptions *opt)
{
    Game g;
    const char *end = "time";
    int rc = 0;

    /* GIVEN: copy the grid so points can be erased. */
    memset(&g, 0, sizeof g);
    g.rows = m->rows;
    g.cols = m->cols;
    g.grid = calloc((size_t)m->rows, sizeof *g.grid);
    if (g.grid == NULL)
        return 1;
    for (int r = 0; r < m->rows; r++) {
        g.grid[r] = malloc((size_t)m->cols + 1);
        if (g.grid[r] == NULL) {
            rc = 1;
            goto done;
        }
        memcpy(g.grid[r], m->grid[r], (size_t)m->cols + 1);
    }

    /* GIVEN: starting cell. --start is used by the grader. */
    if (opt->has_start) {
        char ch = maze_in_bounds(m, opt->start.row, opt->start.col)
                      ? m->grid[opt->start.row][opt->start.col] : '*';
        if (ch == '*' || ch == 'E') {
            fprintf(stderr, "error: --start must be an open cell that is not an exit\n");
            rc = 1;
            goto done;
        }
        g.pos = opt->start;
    } else {
        srand(opt->has_seed ? opt->seed : (unsigned int)time(NULL));
        g.pos = random_start(m);
    }
    Cell start = g.pos;

    /* GIVEN: scripted mode (--keys) used by the grader. Output format is fixed. */
    if (opt->keys != NULL) {
        end = "keys";
        for (const char *k = opt->keys; *k && !g.at_exit; k++) {
            int key = term_map_char((unsigned char)*k);
            if (key == KEY_QUIT) {
                end = "quit";
                break;
            }
            apply_key(&g, key);
        }
        if (g.at_exit)
            end = "exit";
        printf("start: (%d, %d)\nscore: %d\nmoves: %d\nend: %s\n",
               start.row, start.col, g.score, g.moves, end);
        goto done;
    }

    term_init();
    time_t t0 = time(NULL);
    int shown = opt->time_limit;
    render(&g, shown);
    for (;;) {
        int left = opt->time_limit - (int)(time(NULL) - t0);
        if (left <= 0) {
            end = "time";
            break;
        }
        int key = term_read_key(100);
        if (key == KEY_QUIT) {
            end = "quit";
            break;
        }
        if (key != KEY_NONE)
            apply_key(&g, key);
        if (key != KEY_NONE || left != shown) {
            shown = left;
            render(&g, shown);
        }
        if (g.at_exit) {
            end = "exit";
            break;
        }
    }
    term_restore();
    int used = (int)(time(NULL) - t0);
    if (used > opt->time_limit)
        used = opt->time_limit;
    printf("Game over (%s). Score: %d in %d moves, %d s used.\n", end, g.score, g.moves, used);

done:
    for (int r = 0; r < g.rows; r++)
        free(g.grid[r]);
    free(g.grid);
    return rc;
}
