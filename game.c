#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "field.h"
#include "piece.h"

#define HIGHSCORE_FILE "highscore.txt"
#define BASE_DROP_MS 500
#define MIN_DROP_MS 100

static long load_high_score(void)
{
    FILE *f = fopen(HIGHSCORE_FILE, "r");
    long hs = 0;
    if (f) {
        if (fscanf(f, "%ld", &hs) != 1)
            hs = 0;
        fclose(f);
    }
    return hs;
}

static void save_high_score(long hs)
{
    FILE *f = fopen(HIGHSCORE_FILE, "w");
    if (f) {
        fprintf(f, "%ld\n", hs);
        fclose(f);
    }
}

static void spawn_next_piece(game_t *g)
{
    piece_spawn(&g->current, g->next_type);
    g->next_type = rand() % PIECE_TYPES;
    g->can_hold = 1;
}

void game_init(game_t *g)
{
    field_init(g);
    g->score = 0;
    g->high_score = load_high_score();
    g->game_over = 0;
    g->hold_type = -1;
    g->can_hold = 1;
    g->next_type = rand() % PIECE_TYPES;
    spawn_next_piece(g);
}

int game_try_move(game_t *g, int dx, int dy, int drotation)
{
    piece_t backup = g->current;

    g->current.x += dx;
    g->current.y += dy;
    g->current.rotation = (g->current.rotation + drotation + PIECE_ROTATIONS) % PIECE_ROTATIONS;

    if (field_check_collision(g, &g->current)) {
        g->current = backup;
        return 0;
    }
    return 1;
}

static void lock_and_spawn_next(game_t *g)
{
    int lines;
    field_lock_piece(g);
    lines = field_clear_lines(g);
    if (lines > 0) {
        g->score += lines * 100;
        if (g->score > g->high_score) {
            g->high_score = g->score;
            save_high_score(g->high_score);
        }
    }
    spawn_next_piece(g);
    if (field_check_collision(g, &g->current))
        g->game_over = 1;
}

void game_tick(game_t *g)
{
    if (g->game_over)
        return;
    if (!game_try_move(g, 0, 1, 0))
        lock_and_spawn_next(g);
}

void game_hard_drop(game_t *g)
{
    if (g->game_over)
        return;
    while (game_try_move(g, 0, 1, 0))
        ;
    lock_and_spawn_next(g);
}

void game_hold_piece(game_t *g)
{
    if (g->game_over || !g->can_hold)
        return;

    int cur_type = g->current.type;
    if (g->hold_type == -1) {
        g->hold_type = cur_type;
        spawn_next_piece(g);
    } else {
        int temp = g->hold_type;
        g->hold_type = cur_type;
        piece_spawn(&g->current, temp);
    }
    g->can_hold = 0;

    if (field_check_collision(g, &g->current))
        g->game_over = 1;
}

piece_t game_get_ghost_piece(game_t *g)
{
    piece_t ghost = g->current;
    while (1) {
        ghost.y++;
        if (field_check_collision(g, &ghost)) {
            ghost.y--;
            break;
        }
    }
    return ghost;
}

long game_get_drop_interval(game_t *g)
{
    /* Ускорение на 30 мс за каждые 200 очков, но не быстрее MIN_DROP_MS */
    long interval = BASE_DROP_MS - (g->score / 200) * 30;
    if (interval < MIN_DROP_MS)
        interval = MIN_DROP_MS;
    return interval;
}
