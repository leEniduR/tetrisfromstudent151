#include "piece.h"

static const char *shapes[PIECE_TYPES][PIECE_ROTATIONS][PIECE_SIZE] = {
    /* 0: I */
    {
        {
            "....",
            "XXXX",
            "....",
            "...."
        },
        {
            "..X.",
            "..X.",
            "..X.",
            "..X."
        },
        {
            "....",
            "....",
            "XXXX",
            "...."
        },
        {
            ".X..",
            ".X..",
            ".X..",
            ".X.."
        }
    },
    /* 1: O */
    {
        {
            ".XX.",
            ".XX.",
            "....",
            "...."
        },
        {
            ".XX.",
            ".XX.",
            "....",
            "...."
        },
        {
            ".XX.",
            ".XX.",
            "....",
            "...."
        },
        {
            ".XX.",
            ".XX.",
            "....",
            "...."
        }
    },
    /* 2: T */
    {
        {
            ".X..",
            "XXX.",
            "....",
            "...."
        },
        {
            ".X..",
            ".XX.",
            ".X..",
            "...."
        },
        {
            "....",
            "XXX.",
            ".X..",
            "...."
        },
        {
            ".X..",
            "XX..",
            ".X..",
            "...."
        }
    },
    /* 3: S */
    {
        {
            ".XX.",
            "XX..",
            "....",
            "...."
        },
        {
            ".X..",
            ".XX.",
            "..X.",
            "...."
        },
        {
            "....",
            ".XX.",
            "XX..",
            "...."
        },
        {
            "X...",
            "XX..",
            ".X..",
            "...."
        }
    },
    /* 4: Z */
    {
        {
            "XX..",
            ".XX.",
            "....",
            "...."
        },
        {
            "..X.",
            ".XX.",
            ".X..",
            "...."
        },
        {
            "....",
            "XX..",
            ".XX.",
            "...."
        },
        {
            ".X..",
            "XX..",
            "X...",
            "...."
        }
    },
    /* 5: J */
    {
        {
            "X...",
            "XXX.",
            "....",
            "...."
        },
        {
            ".XX.",
            ".X..",
            ".X..",
            "...."
        },
        {
            "....",
            "XXX.",
            "..X.",
            "...."
        },
        {
            ".X..",
            ".X..",
            "XX..",
            "...."
        }
    },
    /* 6: L */
    {
        {
            "..X.",
            "XXX.",
            "....",
            "...."
        },
        {
            ".X..",
            ".X..",
            ".XX.",
            "...."
        },
        {
            "....",
            "XXX.",
            "X...",
            "...."
        },
        {
            "XX..",
            ".X..",
            ".X..",
            "...."
        }
    }
};

int piece_get_cell(int type, int rotation, int px, int py)
{
    if (type < 0 || type >= PIECE_TYPES ||
        rotation < 0 || rotation >= PIECE_ROTATIONS ||
        px < 0 || px >= PIECE_SIZE ||
        py < 0 || py >= PIECE_SIZE)
        return 0;
    return shapes[type][rotation][py][px] == 'X';
}

void piece_spawn(piece_t *p, int type)
{
    p->type = type;
    p->rotation = 0;
    p->x = FIELD_WIDTH / 2 - PIECE_SIZE / 2;
    p->y = 0;
}
