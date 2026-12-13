/* A board of the board editor: a file in the folder boards, NAME.board, 0x2210 bytes. It is what the
 * PS1's editor kept on a memory card behind the card's own header: "ORGBOARD", 4 * style + type, the
 * checksum of the rest, 256 colours, 128 x 64 points. Used by the game (own_boards.c) and by the
 * editor (editor/). */
#pragma once
#include <stdint.h>

#define BOARD_FOLDER L"boards"
#define BOARD_EXT L".board"
enum {
    BOARD_W = 128,
    BOARD_H = 64,        /* the first 32 lines are the top, the others the bottom; nose on the left */
    BOARD_POINTS = BOARD_W * BOARD_H,
    BOARD_NONE = 255,    /* the colour of points outside the board's outline */
    BOARD_SIZE = 0x2210,
};

typedef struct {
    int style;             /* 0 free style, 1 all-around, 2 alpine */
    int type;              /* 0 to 2: TYPE-1 to TYPE-3 */
    uint16_t colours[256]; /* the PS1's: 5 bits red, green, blue, and 0x8000; BOARD_NONE is 0 */
    uint8_t points[BOARD_POINTS];
} Board;

int board_unpack(Board *b, const uint8_t *file); /* 1 = good */
void board_pack(const Board *b, uint8_t *file);
int board_read(Board *b, const wchar_t *path);
int board_write(const Board *b, const wchar_t *path);
