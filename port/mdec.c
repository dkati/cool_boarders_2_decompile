/* MDEC (movie decoder): run-length decoding, IDCT and YUV -> RGB of 16x16
 * macroblocks, as the PS1 hardware does. Fed through 0x1F801820 / DMA channel 0,
 * read through 0x1F801820 / DMA channel 1. */
#include "runtime.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

static u8 qt_y[64], qt_c[64];
static s16 scale[64];
static int zagzig[64];
static double cosines[8][8];

static u32 *in;
static u32 in_len, in_cap, in_need;
static int cmd;     /* current command (1 decode, 2 quant, 3 scale), 0 idle */
static u32 cmd_word;
static u32 *out;
static u32 out_len, out_pos, out_cap;
static int enable_in = 1, enable_out = 1;

static void init_tables(void)
{
    static const int zigzag[64] = {
        0, 1, 5, 6, 14, 15, 27, 28, 2, 4, 7, 13, 16, 26, 29, 42,
        3, 8, 12, 17, 25, 30, 41, 43, 9, 11, 18, 24, 31, 40, 44, 53,
        10, 19, 23, 32, 39, 45, 52, 54, 20, 22, 33, 38, 46, 51, 55, 60,
        21, 34, 37, 47, 50, 56, 59, 61, 35, 36, 48, 49, 57, 58, 62, 63};
    static int done;
    if (done)
        return;
    done = 1;
    for (int i = 0; i < 64; i++)
        zagzig[zigzag[i]] = i;
    for (int x = 0; x < 8; x++)
        for (int u = 0; u < 8; u++)
            cosines[x][u] = (u ? 1.0 : M_SQRT1_2) * cos((2 * x + 1) * u * M_PI / 16) / 2;
}

static void out_push(u32 w)
{
    if (out_len == out_cap) {
        out_cap = out_cap ? out_cap * 2 : 4096;
        out = realloc(out, out_cap * 4);
    }
    out[out_len++] = w;
}

static inline int sx10(int v)
{
    return (v ^ 0x200) - 0x200;
}

/* run-length decode one 8x8 block; returns the position after it */
static u32 rl_block(double blk[64], const u16 *src, u32 pos, u32 n, const u8 *qt)
{
    s32 coef[64] = {0};
    u16 h;
    do {
        if (pos >= n)
            return pos;
        h = src[pos++];
    } while (h == 0xFE00);
    int q = (h >> 10) & 63;
    int k = 0;
    s32 val = sx10(h & 0x3FF) * qt[0];
    for (;;) {
        if (q == 0)
            val = sx10(h & 0x3FF) * 2;
        val = val < -0x400 ? -0x400 : val > 0x3FF ? 0x3FF : val;
        coef[q ? zagzig[k] : k] = val;
        if (pos >= n)
            break;
        h = src[pos++];
        k += ((h >> 10) & 63) + 1;
        if (k > 63)
            break;
        val = (sx10(h & 0x3FF) * qt[k] * q + 4) / 8;
    }
    /* inverse DCT */
    double tmp[64];
    for (int y = 0; y < 8; y++)
        for (int u = 0; u < 8; u++) {
            double s = 0;
            for (int v = 0; v < 8; v++)
                s += cosines[y][v] * coef[v * 8 + u];
            tmp[y * 8 + u] = s;
        }
    for (int y = 0; y < 8; y++)
        for (int x = 0; x < 8; x++) {
            double s = 0;
            for (int u = 0; u < 8; u++)
                s += cosines[x][u] * tmp[y * 8 + u];
            blk[y * 8 + x] = s;
        }
    return pos;
}

static inline int clamp8(double v)
{
    int i = (int)lround(v);
    return i < -128 ? -128 : i > 127 ? 127 : i;
}

static void decode(void)
{
    int depth = (cmd_word >> 27) & 3; /* 0 4-bit, 1 8-bit, 2 24-bit, 3 15-bit */
    int is_signed = (cmd_word >> 26) & 1;
    int bit15 = (cmd_word >> 25) & 1;
    const u16 *src = (const u16 *)in;
    u32 n = in_len * 2, pos = 0;
    out_len = out_pos = 0;
    for (;;) {
        /* only end-of-data padding left: the command is finished */
        while (pos < n && src[pos] == 0xFE00)
            pos++;
        if (pos >= n)
            break;
        if (depth >= 2) {
            double cr[64], cb[64], y[4][64];
            pos = rl_block(cr, src, pos, n, qt_c);
            pos = rl_block(cb, src, pos, n, qt_c);
            if (getenv("CB2_MDECDBG")) {
                static long blocks, colored;
                blocks++;
                for (int i = 0; i < 64; i++)
                    if (cr[i] > 1 || cr[i] < -1 || cb[i] > 1 || cb[i] < -1) {
                        colored++;
                        break;
                    }
                if (blocks % 2000 == 0)
                    fprintf(stderr, "mdec: %ld macroblocks, %ld with colour\n", blocks, colored);
            }
            for (int b = 0; b < 4; b++)
                pos = rl_block(y[b], src, pos, n, qt_y);
            u8 rgb[16 * 16 * 3];
            for (int py = 0; py < 16; py++)
                for (int px = 0; px < 16; px++) {
                    int b = (py >= 8) * 2 + (px >= 8);
                    double Y = y[b][(py & 7) * 8 + (px & 7)];
                    int ci = (py / 2) * 8 + px / 2;
                    int r = clamp8(Y + 1.402 * cr[ci]);
                    int g = clamp8(Y - 0.3437 * cb[ci] - 0.7143 * cr[ci]);
                    int bl = clamp8(Y + 1.772 * cb[ci]);
                    if (!is_signed) {
                        r += 128;
                        g += 128;
                        bl += 128;
                    }
                    u8 *p = rgb + (py * 16 + px) * 3;
                    p[0] = (u8)r;
                    p[1] = (u8)g;
                    p[2] = (u8)bl;
                }
            if (depth == 2) {
                for (int i = 0; i < 16 * 16 * 3; i += 4)
                    out_push((u32)rgb[i] | (u32)rgb[i + 1] << 8 | (u32)rgb[i + 2] << 16 |
                             (u32)rgb[i + 3] << 24);
            } else {
                for (int i = 0; i < 256; i += 2) {
                    u32 w = 0;
                    for (int h = 0; h < 2; h++) {
                        const u8 *p = rgb + (i + h) * 3;
                        u32 c = (u32)(p[0] >> 3) | (u32)(p[1] >> 3) << 5 | (u32)(p[2] >> 3) << 10 |
                                (u32)bit15 << 15;
                        w |= c << (h * 16);
                    }
                    out_push(w);
                }
            }
        } else { /* monochrome */
            double y[64];
            pos = rl_block(y, src, pos, n, qt_y);
            u8 pix[64];
            for (int i = 0; i < 64; i++)
                pix[i] = (u8)(clamp8(y[i]) + (is_signed ? 0 : 128));
            if (depth == 1) {
                for (int i = 0; i < 64; i += 4)
                    out_push((u32)pix[i] | (u32)pix[i + 1] << 8 | (u32)pix[i + 2] << 16 |
                             (u32)pix[i + 3] << 24);
            } else {
                for (int i = 0; i < 64; i += 8) {
                    u32 w = 0;
                    for (int k = 0; k < 8; k++)
                        w |= (u32)(pix[i + k] >> 4) << (k * 4);
                    out_push(w);
                }
            }
        }
    }
}

static void in_push(u32 w)
{
    if (in_len == in_cap) {
        in_cap = in_cap ? in_cap * 2 : 4096;
        in = realloc(in, in_cap * 4);
    }
    in[in_len++] = w;
}

void mdec_write_cmd(u32 w)
{
    init_tables();
    if (!cmd) {
        cmd_word = w;
        cmd = w >> 29;
        in_len = 0;
        switch (cmd) {
        case 1:
            in_need = w & 0xFFFF;
            break;
        case 2:
            in_need = (w & 1) ? 32 : 16;
            break;
        case 3:
            in_need = 32;
            break;
        default:
            cmd = 0;
            return;
        }
        if (in_need == 0)
            cmd = 0;
        return;
    }
    in_push(w);
    if (in_len < in_need)
        return;
    if (cmd == 1) {
        decode();
    } else if (cmd == 2) {
        const u8 *b = (const u8 *)in;
        memcpy(qt_y, b, 64);
        if (cmd_word & 1)
            memcpy(qt_c, b + 64, 64);
        if (getenv("CB2_MDECDBG"))
            fprintf(stderr, "mdec qt cmd %08X y0 %d c0 %d c1 %d\n", cmd_word, qt_y[0], qt_c[0], qt_c[1]);
    } else {
        memcpy(scale, in, 128);
    }
    cmd = 0;
}

void mdec_write_ctrl(u32 w)
{
    if (w & 0x80000000u) {
        cmd = 0;
        in_len = out_len = out_pos = 0;
    }
    enable_in = (w >> 30) & 1;
    enable_out = (w >> 29) & 1;
}

u32 mdec_read_data(void)
{
    return out_pos < out_len ? out[out_pos++] : 0;
}

u32 mdec_status(void)
{
    u32 s = 0;
    int have_out = out_pos < out_len;
    if (!have_out)
        s |= 1u << 31; /* output FIFO empty */
    if (cmd || have_out)
        s |= 1u << 29; /* busy */
    if (enable_in)
        s |= 1u << 28;
    if (enable_out && have_out)
        s |= 1u << 27;
    s |= ((cmd_word >> 25) & 0xF) << 23;
    s |= (cmd ? (in_need - in_len - 1) : 0xFFFF) & 0xFFFF;
    return s;
}
