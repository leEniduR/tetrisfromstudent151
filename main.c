#include <stdlib.h>
#include <time.h>
#include "tetris.h"
#include "terminal.h"
#include "game.h"
#include "render.h"

#define TICK_MS 16

static long timespec_diff_ms(struct timespec *a, struct timespec *b)
{
    long sec_diff = a->tv_sec - b->tv_sec;
    long nsec_diff = a->tv_nsec - b->tv_nsec;
    return sec_diff * 1000 + nsec_diff / 1000000;
}

static void handle_key(game_t *g, int key)
{
    switch (key) {
    case 'a':
    case 'A':
        game_try_move(g, -1, 0, 0);
        break;
    case 'd':
    case 'D':
        game_try_move(g, 1, 0, 0);
        break;
    case 's':
    case 'S':
        game_try_move(g, 0, 1, 0);
        break;
    case 'w':
    case 'W':
        game_try_move(g, 0, 0, 1);
        break;
    case ' ':
        game_hard_drop(g);
        break;
    case 'c':
    case 'C':
        game_hold_piece(g);
        break;
    default:
        break;
    }
}

int main(void)
{
    game_t g;
    struct timespec now, last_tick;
    int running = 1;

    srand((unsigned int)time(NULL));
    terminal_enable_raw_mode();
    game_init(&g);
    clock_gettime(CLOCK_MONOTONIC, &last_tick);

    while (running) {
        int key = terminal_read_key();
        if (key == 'q' || key == 'Q') {
            running = 0;
        } else if (g.game_over && (key == 'r' || key == 'R')) {
            game_init(&g);
            clock_gettime(CLOCK_MONOTONIC, &last_tick);
        } else if (key != -1 && !g.game_over) {
            handle_key(&g, key);
        }

        clock_gettime(CLOCK_MONOTONIC, &now);
        long drop_ms = game_get_drop_interval(&g);
        if (!g.game_over && timespec_diff_ms(&now, &last_tick) >= drop_ms) {
            game_tick(&g);
            last_tick = now;
        }

        render_draw(&g);

        struct timespec sleep_time = { 0, TICK_MS * 1000000L };
        nanosleep(&sleep_time, NULL);
    }

    terminal_disable_raw_mode();
    return 0;
}
