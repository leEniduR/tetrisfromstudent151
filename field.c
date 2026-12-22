#include <string.h>
#include "field.h"
#include "piece.h"

void field_init(game_t *g)
{
    memset(g->cells, 0, sizeof(g->cells));
}

int field_check_collision(game_t *g, piece_t *p)
{
    int px, py;
    for (py = 0; py < PIECE_SIZE; py++) {
        for (px = 0; px < PIECE_SIZE; px++) {
            if (!piece_get_cell(p->type, p->rotation, px, py))
                continue;
            int fx = p->x + px;
            int fy = p->y + py;
            if (fx < 0 || fx >= FIELD_WIDTH || fy >= FIELD_HEIGHT)
                return 1;
            if (fy >= 0 && g->cells[fy][fx] != 0)
                return 1;
        }
    }
    return 0;
}

void field_lock_piece(game_t *g)
{
    piece_t *p = &g->current;
    int px, py;
    for (py = 0; py < PIECE_SIZE; py++) {
        for (px = 0; px < PIECE_SIZE; px++) {
            if (!piece_get_cell(p->type, p->rotation, px, py))
                continue;
            int fx = p->x + px;
            int fy = p->y + py;
            if (fy >= 0 && fy < FIELD_HEIGHT && fx >= 0 && fx < FIELD_WIDTH)
                g->cells[fy][fx] = p->type + 1;
        }
    }
}

static int row_is_full(game_t *g, int row)
{
    int x;
    for (x = 0; x < FIELD_WIDTH; x++) {
        if (g->cells[row][x] == 0)
            return 0;
    }
    return 1;
}

static void remove_row(game_t *g, int row)
{
    int y, x;
    for (y = row; y > 0; y--) {
        for (x = 0; x < FIELD_WIDTH; x++)
            g->cells[y][x] = g->cells[y - 1][x];
    }
    for (x = 0; x < FIELD_WIDTH; x++)
        g->cells[0][x] = 0;
}

int field_clear_lines(game_t *g)
{
    int y = FIELD_HEIGHT - 1;
    int cleared = 0;

    while (y >= 0) {
        if (row_is_full(g, y)) {
            remove_row(g, y);
            cleared++;
        } else {
            y--;
        }
    }
    return cleared;
}
