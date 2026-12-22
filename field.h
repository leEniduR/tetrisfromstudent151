#ifndef FIELD_H
#define FIELD_H

#include "tetris.h"

void field_init(game_t *g);
int field_check_collision(game_t *g, piece_t *p);
void field_lock_piece(game_t *g);
int field_clear_lines(game_t *g);

#endif
