/* Reading and writing a board of the board editor */
#include "board_file.h"
#include <stdio.h>
#include <string.h>

enum { KIND = 8, SUM = 12, COLOURS = 0x10, POINTS = 0x210 };

static uint32_t get(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

static void put(uint8_t *p, uint32_t v)
{
    for (int i = 0; i < 4; i++)
        p[i] = (uint8_t)(v >> i * 8);
}

/* The same as the game's Card_Checksum (src/game/saves.c) */
static uint32_t checksum(const uint8_t *p, int size)
{
    uint32_t sum = 0x6B383658;
    for (int i = 0; i < size; i++)
        sum ^= (uint32_t)p[i] << (i & 31) | (uint32_t)p[i] << ((32 - i) & 31);
    return sum;
}

int board_unpack(Board *b, const uint8_t *file)
{
    uint32_t kind = get(file + KIND);
    if (memcmp(file, "ORGBOARD", 8) || kind >= 12 || kind % 4 == 3 ||
        get(file + SUM) != checksum(file + COLOURS, BOARD_SIZE - COLOURS))
        return 0;
    b->style = (int)kind / 4;
    b->type = kind % 4;
    for (int i = 0; i < 256; i++)
        b->colours[i] = (uint16_t)(file[COLOURS + i * 2] | file[COLOURS + i * 2 + 1] << 8);
    memcpy(b->points, file + POINTS, BOARD_POINTS);
    return 1;
}

void board_pack(const Board *b, uint8_t *file)
{
    memcpy(file, "ORGBOARD", 8);
    put(file + KIND, (uint32_t)(b->style * 4 + b->type));
    for (int i = 0; i < 256; i++) {
        file[COLOURS + i * 2] = (uint8_t)b->colours[i];
        file[COLOURS + i * 2 + 1] = (uint8_t)(b->colours[i] >> 8);
    }
    memcpy(file + POINTS, b->points, BOARD_POINTS);
    put(file + SUM, checksum(file + COLOURS, BOARD_SIZE - COLOURS));
}

int board_read(Board *b, const wchar_t *path)
{
    uint8_t file[BOARD_SIZE];
    FILE *f = _wfopen(path, L"rb");
    if (!f)
        return 0;
    size_t n = fread(file, 1, sizeof file, f);
    fclose(f);
    return n == sizeof file && board_unpack(b, file);
}

int board_write(const Board *b, const wchar_t *path)
{
    uint8_t file[BOARD_SIZE];
    board_pack(b, file);
    FILE *f = _wfopen(path, L"wb");
    if (!f)
        return 0;
    size_t n = fwrite(file, 1, sizeof file, f);
    return (fclose(f) == 0) & (n == sizeof file);
}
