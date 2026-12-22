#ifndef TETRIS_H
#define TETRIS_H

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20

#define PIECE_TYPES 7
#define PIECE_SIZE 4
#define PIECE_ROTATIONS 4

typedef struct {
    int type;       /* 0..6 тип фигуры (I, O, T, S, Z, J, L) */
    int rotation;   /* 0..3 текущий поворот */
    int x, y;       /* позиция левого верхнего угла сетки 4x4 на поле */
} piece_t;

typedef struct {
    int cells[FIELD_HEIGHT][FIELD_WIDTH]; /* 0 - пусто, >0 - тип фигуры + 1 */
    piece_t current;
    int next_type;
    int hold_type;      /* -1 если пусто */
    int can_hold;       /* 1 если можно использовать hold в текущем ходе */
    long score;
    long high_score;
    int game_over;
} game_t;

#endif
