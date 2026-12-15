/* Movies: reads the .STR files straight from the disc image and decodes their pictures.
 * This does the work of the PS1's streaming library (St...) and its MDEC chip.
 *
 * A movie is a row of 2352-byte sectors, 150 a second: 4 or 5 of 5 hold a piece of a picture, every
 * 8th holds sound (sound.c plays it). A picture is 320 x 240 in blocks of 16 x 16, each 6 pieces of
 * 8 x 8: two for colour at half size, four for brightness, stored like in MPEG-1. */
#include "runtime.h"
#include "big_buffer.h"
#include <math.h>
#include <stdio.h>

int cd_read_raw(u32 lba, u8 *out); /* cdrom.c */
int cd_find_file(const char *name, u32 *lba, u32 *size);
u32 cd_loc_to_lba(u32 addr);
void sound_movie(u32 lba, u32 end); /* sound.c */

enum { W = 320, H = 240, RAW = 2352, PIECE = 2016 };

static u32 next_lba, end_lba;
static u8 data[0x20000 + 8]; /* the packed picture */
static u8 picture[H][W * 3];

/* ---- unpacking: variable-length codes ------------------------------------- */
/* Codes of equal length follow each other, so a group has its length, its highest code and then
   the meaning (zeros before the value, value) from the highest code down. The sign bit follows. */
static const struct { u8 len, count; u16 top; u8 mean[32][2]; } groups[] = {
    {2, 1, 3, {{0, 1}}},
    {3, 1, 3, {{1, 1}}},
    {4, 2, 5, {{2, 1}, {0, 2}}},
    {5, 3, 7, {{3, 1}, {4, 1}, {0, 3}}},
    {6, 4, 7, {{5, 1}, {1, 2}, {6, 1}, {7, 1}}},
    {7, 4, 7, {{8, 1}, {0, 4}, {9, 1}, {2, 2}}},
    {8, 8, 39, {{10, 1}, {0, 5}, {1, 3}, {3, 2}, {11, 1}, {12, 1}, {0, 6}, {13, 1}}},
    {10, 8, 15, {{4, 2}, {14, 1}, {15, 1}, {1, 4}, {2, 3}, {0, 7}, {5, 2}, {16, 1}}},
    {12, 16, 31, {{17, 1}, {6, 2}, {0, 8}, {3, 3}, {1, 5}, {18, 1}, {19, 1}, {0, 9},
                  {20, 1}, {21, 1}, {7, 2}, {2, 4}, {0, 10}, {4, 3}, {8, 2}, {0, 11}}},
    {13, 16, 31, {{22, 1}, {23, 1}, {24, 1}, {25, 1}, {26, 1}, {0, 12}, {0, 13}, {0, 14},
                  {0, 15}, {1, 6}, {1, 7}, {2, 5}, {3, 4}, {5, 3}, {9, 2}, {10, 2}}},
    {14, 16, 31, {{0, 16}, {0, 17}, {0, 18}, {0, 19}, {0, 20}, {0, 21}, {0, 22}, {0, 23},
                  {0, 24}, {0, 25}, {0, 26}, {0, 27}, {0, 28}, {0, 29}, {0, 30}, {0, 31}}},
    {15, 16, 31, {{1, 8}, {1, 9}, {1, 10}, {1, 11}, {1, 12}, {1, 13}, {1, 14}, {0, 32},
                  {0, 33}, {0, 34}, {0, 35}, {0, 36}, {0, 37}, {0, 38}, {0, 39}, {0, 40}}},
    {16, 16, 31, {{27, 1}, {28, 1}, {29, 1}, {30, 1}, {31, 1}, {11, 2}, {12, 2}, {13, 2},
                  {14, 2}, {15, 2}, {16, 2}, {6, 3}, {1, 15}, {1, 16}, {1, 17}, {1, 18}}},
};
static u16 *codes; /* [0x10000] by the next 16 bits: length << 11 | zeros << 6 | value; 0 = not a code */

static u32 bit_pos, bit_end;

static u32 peek(int n)
{
    /* the bits are in 16-bit words, the highest first */
    u32 w = bit_pos / 16 * 2;
    u64 v = (u64)(data[w] | data[w + 1] << 8) << 32 | (u32)(data[w + 2] | data[w + 3] << 8) << 16 |
            (data[w + 4] | data[w + 5] << 8);
    return (u32)(v >> (48 - bit_pos % 16 - n)) & ((1u << n) - 1);
}

static s32 take_signed(int n)
{
    s32 v = (s32)(peek(n) << (32 - n)) >> (32 - n);
    bit_pos += n;
    return v;
}

/* ---- 8 x 8 pieces ---------------------------------------------------------- */
static const u8 steps[64] = { /* how coarse each value is stored */
    2, 16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27,
    27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34,
    35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83};
static u8 place[64]; /* where each value goes: diagonally from the top left */
static double cosines[8][8];

static void init_tables(void)
{
    int n = 0;
    if (cosines[0][0] != 0)
        return;
    codes = big_buffer(0x10000 * sizeof *codes); /* not among the variables: big_buffer.h */
    for (int d = 0; d < 15; d++)
        for (int i = 0; i <= d; i++) {
            int x = d & 1 ? d - i : i, y = d - x;
            if (x < 8 && y < 8)
                place[n++] = (u8)(y * 8 + x);
        }
    for (int x = 0; x < 8; x++)
        for (int u = 0; u < 8; u++)
            cosines[x][u] = (u ? 1.0 : M_SQRT1_2) * cos((2 * x + 1) * u * M_PI / 16) / 2;
    for (unsigned g = 0; g < sizeof groups / sizeof groups[0]; g++)
        for (int i = 0; i < groups[g].count; i++) {
            int rest = 16 - groups[g].len;
            u32 first = (u32)(groups[g].top - i) << rest;
            for (u32 k = 0; k < 1u << rest; k++)
                codes[first + k] = (u16)(groups[g].len << 11 | groups[g].mean[i][0] << 6 | groups[g].mean[i][1]);
        }
}

static s32 limit(s32 v)
{
    return v < -0x400 ? -0x400 : v > 0x3FF ? 0x3FF : v;
}

static int read_piece(double out[64], int scale) /* 0 = the data is damaged */
{
    s32 v[64] = {0};
    double half[64];
    int at = 0;
    v[0] = limit(take_signed(10) * steps[0]);
    for (;;) {
        s32 value;
        u32 next = peek(16);
        if (bit_pos > bit_end)
            return 0;
        if (next >> 14 == 2) { /* 10: the rest is 0 */
            bit_pos += 2;
            break;
        }
        if (next >> 10 == 1) { /* 000001: a rare value, not packed */
            bit_pos += 6;
            at += (int)peek(6) + 1;
            bit_pos += 6;
            value = take_signed(10);
        } else {
            u32 code = codes[next];
            if (!code)
                return 0;
            at += (int)(code >> 6 & 31) + 1;
            value = (s32)(code & 63);
            bit_pos += code >> 11;
            if (peek(1))
                value = -value;
            bit_pos++;
        }
        if (at > 63)
            return 0;
        v[place[at]] = limit((value * steps[at] * scale + 4) / 8);
    }
    for (int y = 0; y < 8; y++) /* from frequencies to points (inverse DCT) */
        for (int u = 0; u < 8; u++) {
            double s = 0;
            for (int k = 0; k < 8; k++)
                s += cosines[y][k] * v[k * 8 + u];
            half[y * 8 + u] = s;
        }
    for (int y = 0; y < 8; y++)
        for (int x = 0; x < 8; x++) {
            double s = 0;
            for (int u = 0; u < 8; u++)
                s += cosines[x][u] * half[y * 8 + u];
            out[y * 8 + x] = s;
        }
    return 1;
}

static u8 level(double v)
{
    long i = lround(v);
    return (u8)(i < -128 ? 0 : i > 127 ? 255 : i + 128);
}

static int decode(u32 size)
{
    int scale = data[4] | data[5] << 8;
    init_tables();
    if (data[6] != 2) /* the only version on this disc */
        return 0;
    bit_pos = 8 * 8;
    bit_end = size * 8;
    for (int left = 0; left < W; left += 16)
        for (int top = 0; top < H; top += 16) {
            double cr[64], cb[64], bright[4][64];
            int good = read_piece(cr, scale) && read_piece(cb, scale);
            for (int i = 0; i < 4 && good; i++)
                good = read_piece(bright[i], scale);
            if (!good)
                return 0;
            for (int y = 0; y < 16; y++)
                for (int x = 0; x < 16; x++) {
                    u8 *p = picture[top + y] + (left + x) * 3;
                    double b = bright[y / 8 * 2 + x / 8][y % 8 * 8 + x % 8];
                    int c = y / 2 * 8 + x / 2;
                    p[0] = level(b + 1.402 * cr[c]);
                    p[1] = level(b - 0.3437 * cb[c] - 0.7143 * cr[c]);
                    p[2] = level(b + 1.772 * cb[c]);
                }
        }
    return 1;
}

/* ---- for the game (src/ovl/shared/Movie_Play.c) ------------------ */
void port_movie_start(const u32 *file) /* place on the disc, size */
{
    next_lba = cd_loc_to_lba((u32)(uintptr_t)file);
    end_lba = next_lba + (file[1] + 2047) / 2048;
    sound_movie(next_lba, end_lba);
}

void port_movie_end(void)
{
    sound_movie(0, 0);
}

/* Picture n, or the one before again if it is damaged; NULL = the movie is over */
const void *port_movie_picture(s32 n)
{
    /* a picture's sector: 24 bytes of the CD's own, then 0x0160, type, piece, pieces, picture, size */
    u8 s[RAW];
    u32 size = 0;
    int pieces = 0;
    for (; next_lba < end_lba && cd_read_raw(next_lba, s); next_lba++) {
        const u16 *h = (const u16 *)(s + 24);
        s32 number = (s32)(h[4] | h[5] << 16);
        if ((s[18] & 4) || h[0] != 0x0160 || number < n || h[2] >= 0x20000 / PIECE)
            continue;
        if (number > n)
            break;
        size = h[6] | (u32)h[7] << 16;
        memcpy(data + h[2] * PIECE, s + 56, PIECE);
        if (++pieces == h[3]) {
            next_lba++;
            break;
        }
    }
    if (!pieces)
        return NULL;
    if (!decode(size < 0x20000 ? size : 0x20000))
        fprintf(stderr, "movie: picture %d is damaged\n", n);
    return picture;
}

/* One picture of a movie, 320 x 240 x 3, while none plays; NULL = it cannot be read. rivals.c */
const u8 *movie_still(const char *name, u32 n)
{
    u32 lba, size, before = n < 10 ? 0 : (n - 10) * 5; /* a picture takes 5 sectors */
    const u8 *found;
    if (!cd_find_file(name, &lba, &size))
        return NULL;
    next_lba = lba + before;
    end_lba = lba + (size + 2047) / 2048;
    found = port_movie_picture((s32)n);
    next_lba = end_lba = 0;
    return found;
}
