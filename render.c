#include <stdio.h>
#include "render.h"
#include "piece.h"
#include "game.h"

#define GHOST_CELL -1

static void build_display_grid(game_t *g, int grid[FIELD_HEIGHT][FIELD_WIDTH])
{
    int x, y;
    for (y = 0; y < FIELD_HEIGHT; y++)
        for (x = 0; x < FIELD_WIDTH; x++)
            grid[y][x] = g->cells[y][x];

    /* Сначала рисуем ghost piece, чтобы активная фигура рисовалаcь поверх */
    if (!g->game_over) {
        piece_t ghost = game_get_ghost_piece(g);
        for (y = 0; y < PIECE_SIZE; y++) {
            for (x = 0; x < PIECE_SIZE; x++) {
                if (!piece_get_cell(ghost.type, ghost.rotation, x, y))
                    continue;
                int fx = ghost.x + x;
                int fy = ghost.y + y;
                if (fx >= 0 && fx < FIELD_WIDTH && fy >= 0 && fy < FIELD_HEIGHT)
                    grid[fy][fx] = GHOST_CELL;
            }
        }
    }

    /* Текущая активная фигура */
    piece_t *p = &g->current;
    for (y = 0; y < PIECE_SIZE; y++) {
        for (x = 0; x < PIECE_SIZE; x++) {
            if (!piece_get_cell(p->type, p->rotation, x, y))
                continue;
            int fx = p->x + x;
            int fy = p->y + y;
            if (fx >= 0 && fx < FIELD_WIDTH && fy >= 0 && fy < FIELD_HEIGHT)
                grid[fy][fx] = p->type + 1;
        }
    }
}

static void print_mini_piece_row(int type, int row)
{
    int x;
    if (type < 0 || type >= PIECE_TYPES) {
        printf("        ");
        return;
    }
    for (x = 0; x < PIECE_SIZE; x++) {
        if (piece_get_cell(type, 0, x, row))
            printf("[]");
        else
            printf("  ");
    }
}

void render_draw(game_t *g)
{
    int grid[FIELD_HEIGHT][FIELD_WIDTH];
    int x, y;

    build_display_grid(g, grid);

    printf("\x1b[H\x1b[2J");
    printf("Score: %ld   High Score: %ld   Speed: %ld ms\r\n",
           g->score, g->high_score, game_get_drop_interval(g));

    printf("+");
    for (x = 0; x < FIELD_WIDTH; x++) printf("--");
    printf("+\r\n");

    for (y = 0; y < FIELD_HEIGHT; y++) {
        printf("|");
        for (x = 0; x < FIELD_WIDTH; x++) {
            if (grid[y][x] > 0)
                printf("[]");
            else if (grid[y][x] == GHOST_CELL)
                printf("::");
            else
                printf("  ");
        }
        printf("|");

        /* Боковая панель для Next и Hold */
        if (y == 1) {
            printf("   NEXT:");
        } else if (y >= 2 && y <= 5) {
            printf("   ");
            print_mini_piece_row(g->next_type, y - 2);
        } else if (y == 7) {
            printf("   HOLD:%s", g->can_hold ? "" : " (locked)");
        } else if (y >= 8 && y <= 11) {
            printf("   ");
            print_mini_piece_row(g->hold_type, y - 8);
        }

        printf("\r\n");
    }

    printf("+");
    for (x = 0; x < FIELD_WIDTH; x++) printf("--");
    printf("+\r\n");

    if (g->game_over)
        printf("GAME OVER! Press 'r' to restart or 'q' to quit.\r\n");
    else
        printf("a/d: move | w: rotate | s: soft drop | space: hard drop | c: hold | q: quit\r\n");

    fflush(stdout);
}
