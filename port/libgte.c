/* libgte for the PC: PsyQ's 3D maths library. Each function gives the same result as the PS1
 * version and leaves the same values in the GTE registers (gte.c), because the games' own GTE
 * code reads them afterwards. tools/port/gtetest.sh compares them with the original code.
 * Listed in overrides.txt: arguments come in a0-a3 and on the stack, the result goes to v0. */
#include "runtime.h"
#include <math.h>
#include <stdio.h>
#include "libgte_atan.h"

/* 4.12 fixed point: 4096 is 1.0; a full turn is 4096 too */
enum { ONE = 4096, QUARTER = 1024, HALF = 2048, TURN = 4096 };

/* GTE commands */
enum {
    RTPS = 0x0180001, RTPT = 0x0280030, NCLIP = 0x1400006, AVSZ3 = 0x158002D, AVSZ4 = 0x168002E,
    NCS = 0x0C8041E, NCDS = 0x0E80413, NCDT = 0x0F80416, NCCT = 0x118043F,
    SQR0 = 0x0A00428, GPF0 = 0x190003D,
    ROT_V0 = 0x0486012,   /* rotation * V0 */
    ROT_IR = 0x049E012,   /* rotation * IR */
    ROT_IR0 = 0x041E012,  /* the same without the >> 12 */
    ROTTRANS_V0 = 0x0480012 /* rotation * V0 + translation */
};
/* GTE data and control registers */
enum { RGBC = 6, OTZ = 7, IR0 = 8, IR1, IR2, IR3, SXY0 = 12, SXY1, SXY2, SZ3 = 19, RGB0, RGB1, RGB2,
       MAC0 = 24, MAC1, MAC2, MAC3, LZCS = 30, LZCR };
enum { C_ROT = 0, C_TRANS = 5, C_LIGHT = 8, C_BACK = 13, C_COLOR = 16, C_FAR = 21, C_OFX = 24, C_OFY,
       C_H, C_DQA, C_DQB, C_FLAG = 31 };

#define ARG(n) ((n) < 4 ? c->r[4 + (n)] : MEM_LW(c->r[29] + 4 * (n)))
#define SARG(n) ((s32)ARG(n))
#define RET(v) (c->r[2] = (u32)(v))

static u32 get(int reg) { return gte_read_data(0, reg); }
static void put(int reg, u32 v) { gte_write_data(0, reg, v); }
static u32 getc_(int reg) { return gte_read_ctrl(0, reg); }
static void putc_(int reg, u32 v) { gte_write_ctrl(0, reg, v); }
static void cmd(u32 op) { gte_command(0, op); }
static s32 half(u32 a) { return (s16)MEM_LH(a); }
static void store(u32 a, int reg) { MEM_SW(a, get(reg)); }

/* V0, V1 or V2 = the short vector at a */
static void load_v(int n, u32 a)
{
    put(n * 2, MEM_LW(a));
    put(n * 2 + 1, MEM_LW(a + 4));
}

static void load_v3(u32 a, u32 b, u32 d)
{
    load_v(0, a);
    load_v(1, b);
    load_v(2, d);
}

/* a 3x3 matrix into the control registers */
static void load_m(int base, u32 m)
{
    for (int i = 0; i < 5; i++)
        putc_(base + i, MEM_LW(m + 4 * i));
}

static s32 mul12(s32 a, s32 b) { return (s32)((u32)a * (u32)b) >> 12; }

/* ---- tables --------------------------------------------------------------
 * The PS1 library keeps these one behind the other, and for a negative number the square roots
 * read in front of their own table. So they are kept in one array with the same layout. */
enum { T_SIN = 0, T_CATAN = 1026, T_SQRT = 1058, T_INVSQRT = 1260, T_END = T_INVSQRT + 192 };
static s16 tbl[T_END];
static const s16 catan_step[12] = { 511, 302, 159, 81, 41, 20, 10, 5, 3, 1, 0, 0 };

__attribute__((constructor)) static void init_tables(void)
{
    for (int i = 0; i <= QUARTER; i++)
        tbl[T_SIN + i] = (s16)floor(ONE * sin(i * 3.14159265358979323846 / HALF) + 0.5);
    for (int i = 0; i < 12; i++)
        tbl[T_CATAN + 2 * i] = catan_step[i];
    for (int i = 0; i < 192; i++) {
        tbl[T_SQRT + i] = (s16)(ONE * sqrt((i + 64) / 64.0));
        tbl[T_INVSQRT + i] = (s16)(ONE / sqrt((i + 64) / 64.0));
    }
}

/* ---- angles -------------------------------------------------------------- */
static s32 sin_turn(int a) /* 0 <= a < TURN */
{
    if (a <= HALF)
        return tbl[T_SIN + (a <= QUARTER ? a : HALF - a)];
    return -tbl[T_SIN + (a <= HALF + QUARTER ? a - HALF : TURN - a)];
}

void ovr_rsin(CPU *c)
{
    s32 a = SARG(0);
    RET(a < 0 ? -sin_turn(-(u32)a & 0xFFF) : sin_turn(a & 0xFFF));
}

void ovr_rcos(CPU *c)
{
    s32 a = SARG(0);
    RET(sin_turn(((a < 0 ? -(u32)a : (u32)a) + QUARTER) & 0xFFF));
}

/* The RotMatrix functions use another sine table, which repeats a value at every quarter turn:
 * between two of them it is one step late. */
static s32 sin_table(u32 a)
{
    a &= 0xFFF;
    if (a >= HALF)
        return -sin_table(a - HALF);
    return tbl[T_SIN + (a < QUARTER ? a : HALF - 1 - a)];
}

static void sin_cos(s32 a, s32 *sn, s32 *cs)
{
    u32 t = a < 0 ? -(u32)a : (u32)a;
    *sn = a < 0 ? -sin_table(t) : sin_table(t);
    *cs = sin_table(t + QUARTER);
}

void ovr_ratan2(CPU *c)
{
    s32 y = SARG(0), x = SARG(1), v;
    int neg_x = x < 0, neg_y = y < 0;
    if (neg_x)
        x = (s32)-(u32)x;
    if (neg_y)
        y = (s32)-(u32)y;
    if (!x && !y) {
        RET(0);
        return;
    }
    s32 small = y < x ? y : x, big = y < x ? x : y, q = 0;
    if (small & 0x7FE00000)
        q = small / (big >> 10);
    else if (big)
        q = (s32)((u32)small << 10) / big;
    v = atan_table[q];
    if (y >= x)
        v = QUARTER - v;
    if (neg_x)
        v = HALF - v;
    RET(neg_y ? -v : v);
}

/* arc tangent, by turning the vector (1, y) onto the x axis in ever smaller steps */
void ovr_catan(CPU *c)
{
    s32 x = ONE, y = SARG(0), z = 0;
    for (int i = 0; i < 12; i++) {
        s32 dx = y >> i, dy = x >> i;
        if (y < 0) {
            x -= dx;
            y += dy;
            z -= catan_step[i];
        } else {
            x += dx;
            y -= dy;
            z += catan_step[i];
        }
    }
    RET(z);
}

/* ---- square roots -------------------------------------------------------- */
static int count_bits(u32 v) /* leading bits equal to the sign */
{
    put(LZCS, v);
    return (int)get(LZCR);
}

/* v shifted so that its first 8 bits are the index in a square root table (64-255) */
static int root_index(s32 v, int even)
{
    return (even >= 24 ? (s32)((u32)v << (even - 24)) : v >> (24 - even)) - 64;
}

void ovr_Lzc(CPU *c)
{
    RET(count_bits(ARG(0)));
}

void ovr_SquareRoot0(CPU *c) /* integer */
{
    s32 a = SARG(0);
    int n = count_bits(a), even = n & ~1;
    RET(n == 32 ? 0 : (u32)(tbl[T_SQRT + root_index(a, even)] << ((31 - even) >> 1)) >> 12);
}

void ovr_SquareRoot12(CPU *c) /* 4.12 */
{
    s32 a = SARG(0);
    int n = count_bits(a), even = n & ~1, shift = (19 - even) >> 1;
    u32 r = n == 32 ? 0 : (u32)(s32)tbl[T_SQRT + root_index(a, even)];
    RET(shift >= 0 ? r << shift : r >> -shift);
}

static s32 root_steps(s32 a) /* square root of a number near 1.0 (8.24) */
{
    s32 x = (s32)((u32)a + 0x5D50AD), y = (s32)((u32)a - 0x5D50AD);
    static const u8 shift[] = { 1, 2, 3, 4, 4, 5, 6 };
    for (int i = 0; i < 7; i++) {
        s32 dx = y >> shift[i], dy = x >> shift[i];
        x = y < 0 ? x + dx : x - dx;
        y = y < 0 ? y + dy : y - dy;
    }
    return x;
}

void ovr_csqrt(CPU *c)
{
    s32 a = SARG(0), n, r;
    if (!a) {
        RET(0);
        return;
    }
    n = 8 - count_bits(a);
    if (n >= 0) {
        n >>= 1;
        r = root_steps(a >> (2 * n));
    } else {
        n = (n >> 1) + 1;
        r = root_steps((s32)((u32)a << (-2 * n & 31)));
    }
    n -= 6;
    RET(n < 0 ? r >> -n : (s32)((u32)r << n));
}

void ovr_VectorNormal(CPU *c)
{
    u32 in = ARG(0), out = ARG(1), v[3], sum;
    int even, shift;
    for (int i = 0; i < 3; i++)
        put(IR1 + i, v[i] = MEM_LW(in + 4 * i));
    cmd(SQR0);
    sum = get(MAC1) + get(MAC2) + get(MAC3);
    even = count_bits(sum) & ~1;
    shift = (31 - even) >> 1;
    put(IR0, (u32)(s32)tbl[T_INVSQRT + root_index(sum, even)]);
    for (int i = 0; i < 3; i++)
        put(IR1 + i, v[i]);
    cmd(GPF0);
    for (int i = 0; i < 3; i++)
        MEM_SW(out + 4 * i, (s32)get(MAC1 + i) >> (shift & 31));
}

/* ---- matrices in memory -------------------------------------------------- */
#define M(m, row, col) ((m) + 6 * (row) + 2 * (col))

static void mul_matrix(u32 a, u32 b, u32 out) /* out = a * b */
{
    s32 r[3][3];
    load_m(C_ROT, a);
    for (int i = 0; i < 3; i++) {
        put(0, (MEM_LH(M(b, 0, i)) & 0xFFFF) | MEM_LH(M(b, 1, i)) << 16);
        put(1, i == 1 ? (u32)half(M(b, 2, i)) : MEM_LW(M(b, 2, i)));
        cmd(ROT_V0);
        for (int j = 0; j < 3; j++)
            r[j][i] = (s32)get(IR1 + j);
    }
    for (int j = 0; j < 3; j++)
        for (int i = 0; i < 3; i++)
            if (i + j < 4)
                MEM_SH(M(out, j, i), r[j][i]);
    MEM_SW(M(out, 2, 2), r[2][2]); /* a whole word, as on the PS1 */
}

void ovr_MulMatrix0(CPU *c) { mul_matrix(ARG(0), ARG(1), ARG(2)); RET(ARG(2)); }
void ovr_MulMatrix(CPU *c) { mul_matrix(ARG(0), ARG(1), ARG(0)); RET(ARG(0)); }
void ovr_MulMatrix2(CPU *c) { mul_matrix(ARG(0), ARG(1), ARG(1)); RET(ARG(1)); }

void ovr_TransMatrix(CPU *c)
{
    for (int i = 0; i < 3; i++)
        MEM_SW(ARG(0) + 0x14 + 4 * i, MEM_LW(ARG(1) + 4 * i));
    RET(ARG(0));
}

void ovr_ScaleMatrix(CPU *c)
{
    u32 m = ARG(0);
    s32 s[3];
    for (int i = 0; i < 3; i++)
        s[i] = (s32)MEM_LW(ARG(1) + 4 * i);
    for (int i = 0; i < 8; i++)
        MEM_SH(m + 2 * i, mul12(half(m + 2 * i), s[i % 3]));
    MEM_SW(m + 16, mul12(half(m + 16), s[2]));
    RET(m);
}

/* Each value is stored two loads late, as on the PS1: it matters when both are the same matrix. */
void ovr_TransposeMatrix(CPU *c)
{
    static const u8 from[9] = { 0, 3, 6, 1, 4, 7, 2, 5, 8 };
    u32 a = ARG(0), b = ARG(1);
    s32 v[9];
    MEM_SH(b, half(a));
    v[1] = half(a + 2 * from[1]);
    for (int i = 1; i < 9; i++) {
        if (i < 8)
            v[i + 1] = half(a + 2 * from[i + 1]);
        MEM_SH(b + 2 * i, v[i]);
    }
    RET(b);
}

void ovr_RotMatrix(CPU *c)
{
    u32 v = ARG(0), m = ARG(1);
    s32 sx, cx, sy, cy, sz, cz, t;
    sin_cos(half(v), &sx, &cx);
    sin_cos(half(v + 2), &sy, &cy);
    sin_cos(half(v + 4), &sz, &cz);
    MEM_SH(M(m, 0, 2), sy);
    MEM_SH(M(m, 1, 2), -(cy * sx) >> 12);
    MEM_SH(M(m, 2, 2), (cy * cx) >> 12);
    MEM_SH(M(m, 0, 0), (cz * cy) >> 12);
    MEM_SH(M(m, 0, 1), -(sz * cy) >> 12);
    t = (cz * -sy) >> 12;
    MEM_SH(M(m, 1, 0), mul12(sz, cx) - mul12(t, sx));
    MEM_SH(M(m, 2, 0), mul12(sz, sx) + mul12(t, cx));
    t = (sz * -sy) >> 12;
    MEM_SH(M(m, 1, 1), mul12(cz, cx) + mul12(t, sx));
    MEM_SH(M(m, 2, 1), mul12(cz, sx) - mul12(t, cx));
    RET(m);
}

/* turn two rows of a matrix */
static void turn_rows(u32 m, int p, int q, s32 sn, s32 cs)
{
    for (int i = 0; i < 3; i++) {
        s32 a = half(M(m, p, i)), b = half(M(m, q, i));
        MEM_SH(M(m, p, i), (cs * a - sn * b) >> 12);
        MEM_SH(M(m, q, i), (sn * a + cs * b) >> 12);
    }
}

static void rot_axis(CPU *c, int p, int q, int sign)
{
    s32 sn, cs;
    sin_cos(SARG(0), &sn, &cs);
    turn_rows(ARG(1), p, q, sn * sign, cs);
    RET(ARG(1));
}

void ovr_RotMatrixX(CPU *c) { rot_axis(c, 1, 2, 1); }
void ovr_RotMatrixY(CPU *c) { rot_axis(c, 0, 2, -1); }
void ovr_RotMatrixZ(CPU *c) { rot_axis(c, 0, 1, 1); }

/* ---- matrix * vector ----------------------------------------------------- */
void ovr_ApplyMatrixLV(CPU *c) /* 32-bit vector: done in two halves of 15 bits */
{
    s32 hi[3], lo[3], r[3];
    load_m(C_ROT, ARG(0));
    for (int i = 0; i < 3; i++) {
        s32 v = (s32)MEM_LW(ARG(1) + 4 * i);
        u32 a = v < 0 ? -(u32)v : (u32)v;
        hi[i] = (s32)a >> 15;
        lo[i] = a & 0x7FFF;
        if (v < 0) {
            hi[i] = -hi[i];
            lo[i] = -lo[i];
        }
    }
    for (int i = 0; i < 3; i++)
        put(IR1 + i, hi[i]);
    cmd(ROT_IR0);
    for (int i = 0; i < 3; i++)
        r[i] = (s32)get(MAC1 + i);
    for (int i = 0; i < 3; i++)
        put(IR1 + i, lo[i]);
    cmd(ROT_IR);
    for (int i = 0; i < 3; i++)
        MEM_SW(ARG(2) + 4 * i, get(MAC1 + i) + ((u32)r[i] << 3));
    RET(ARG(2));
}

void ovr_ApplyMatrixSV(CPU *c)
{
    load_m(C_ROT, ARG(0));
    load_v(0, ARG(1));
    cmd(ROT_V0);
    for (int i = 0; i < 3; i++)
        MEM_SH(ARG(2) + 2 * i, get(IR1 + i));
    RET(ARG(2));
}

void ovr_RotTransSV(CPU *c)
{
    load_v(0, ARG(0));
    cmd(ROTTRANS_V0);
    store(ARG(1) + 4, IR3);
    MEM_SH(ARG(1), get(IR1));
    MEM_SH(ARG(1) + 2, get(IR2));
    MEM_SW(ARG(2), getc_(C_FLAG));
}

/* ---- control registers --------------------------------------------------- */
enum { STACK_MAX = 20 };
static u32 m_stack[STACK_MAX][8];
static int m_top;

void ovr_PushMatrix(CPU *c)
{
    if (m_top >= STACK_MAX) {
        printf("PushMatrix: no room for another matrix\n");
        return;
    }
    for (int i = 0; i < 8; i++)
        m_stack[m_top][i] = getc_(C_ROT + i);
    m_top++;
}

void ovr_PopMatrix(CPU *c)
{
    if (m_top <= 0) {
        printf("PopMatrix: no matrix left\n");
        return;
    }
    m_top--;
    for (int i = 0; i < 8; i++)
        putc_(C_ROT + i, m_stack[m_top][i]);
}

void ovr_SetRotMatrix(CPU *c) { load_m(C_ROT, ARG(0)); }
void ovr_SetLightMatrix(CPU *c) { load_m(C_LIGHT, ARG(0)); }
void ovr_SetColorMatrix(CPU *c) { load_m(C_COLOR, ARG(0)); }

void ovr_SetTransMatrix(CPU *c)
{
    for (int i = 0; i < 3; i++)
        putc_(C_TRANS + i, MEM_LW(ARG(0) + 0x14 + 4 * i));
}

static void set_color(CPU *c, int base)
{
    for (int i = 0; i < 3; i++)
        putc_(base + i, ARG(i) << 4);
}

void ovr_SetBackColor(CPU *c) { set_color(c, C_BACK); }
void ovr_SetFarColor(CPU *c) { set_color(c, C_FAR); }

void ovr_SetGeomOffset(CPU *c)
{
    putc_(C_OFX, ARG(0) << 16);
    putc_(C_OFY, ARG(1) << 16);
}

void ovr_ReadGeomOffset(CPU *c)
{
    MEM_SW(ARG(0), (s32)getc_(C_OFX) >> 16);
    MEM_SW(ARG(1), (s32)getc_(C_OFY) >> 16);
}

void ovr_SetGeomScreen(CPU *c) { putc_(C_H, ARG(0)); }
void ovr_ReadGeomScreen(CPU *c) { RET(getc_(C_H)); }
void ovr_SetDQA(CPU *c) { putc_(C_DQA, ARG(0)); }
void ovr_SetDQB(CPU *c) { putc_(C_DQB, ARG(0)); }

void ovr_ReadSZfifo3(CPU *c)
{
    for (int i = 0; i < 3; i++)
        store(ARG(i), SZ3 - 2 + i);
}

/* ---- light --------------------------------------------------------------- */
void ovr_NormalColor(CPU *c)
{
    load_v(0, ARG(0));
    cmd(NCS);
    store(ARG(1), RGB2);
}

void ovr_NormalColorCol3(CPU *c)
{
    load_v3(ARG(0), ARG(1), ARG(2));
    put(RGBC, MEM_LW(ARG(3)));
    cmd(NCCT);
    for (int i = 0; i < 3; i++)
        store(ARG(4 + i), RGB0 + i);
}

/* ---- points to the screen ------------------------------------------------ */
void ovr_RotTransPers(CPU *c) /* v, sxy, p, flag */
{
    load_v(0, ARG(0));
    cmd(RTPS);
    store(ARG(1), SXY2);
    store(ARG(2), IR0);
    MEM_SW(ARG(3), getc_(C_FLAG));
    RET((s32)get(SZ3) >> 2);
}

/* v0-v3, sxy0-sxy3, p, flag */
static void rot_pers4(CPU *c)
{
    u32 flag;
    load_v3(ARG(0), ARG(1), ARG(2));
    cmd(RTPT);
    for (int i = 0; i < 3; i++)
        store(ARG(4 + i), SXY0 + i);
    flag = getc_(C_FLAG);
    load_v(0, ARG(3));
    cmd(RTPS);
    store(ARG(7), SXY2);
    store(ARG(8), IR0);
    MEM_SW(ARG(9), getc_(C_FLAG) | flag);
}

void ovr_RotTransPers4(CPU *c)
{
    rot_pers4(c);
    RET((s32)get(SZ3) >> 2);
}

void ovr_RotAverage4(CPU *c)
{
    rot_pers4(c);
    cmd(AVSZ4);
    RET(get(OTZ));
}

void ovr_RotAverage3(CPU *c) /* v0-v2, sxy0-sxy2, p, flag */
{
    load_v3(ARG(0), ARG(1), ARG(2));
    cmd(RTPT);
    for (int i = 0; i < 3; i++)
        store(ARG(3 + i), SXY0 + i);
    store(ARG(6), IR0);
    MEM_SW(ARG(7), getc_(C_FLAG));
    cmd(AVSZ3);
    RET(get(OTZ));
}

/* The Nclip functions stop, with a result <= 0, when a triangle shows its back. */
static int nclip(CPU *c, u32 flag_to)
{
    MEM_SW(flag_to, getc_(C_FLAG));
    cmd(NCLIP);
    return (s32)RET(get(MAC0)) > 0;
}

void ovr_RotAverageNclip3(CPU *c) /* v0-v2, sxy0-sxy2, p, otz, flag */
{
    load_v3(ARG(0), ARG(1), ARG(2));
    cmd(RTPT);
    if (!nclip(c, ARG(8)))
        return;
    for (int i = 0; i < 3; i++)
        store(ARG(3 + i), SXY0 + i);
    store(ARG(6), IR0);
    cmd(AVSZ3);
    store(ARG(7), OTZ);
}

void ovr_RotAverageNclip4(CPU *c) /* v0-v3, sxy0-sxy3, p, otz, flag */
{
    u32 flag;
    load_v3(ARG(0), ARG(1), ARG(2));
    cmd(RTPT);
    flag = getc_(C_FLAG);
    if (!nclip(c, ARG(10)))
        return;
    for (int i = 0; i < 3; i++)
        store(ARG(4 + i), SXY0 + i);
    load_v(0, ARG(3));
    cmd(RTPS);
    store(ARG(7), SXY2);
    store(ARG(8), IR0);
    MEM_SW(ARG(10), getc_(C_FLAG) | flag);
    cmd(AVSZ4);
    store(ARG(9), OTZ);
}

/* v0-v2, normals 0-2, colour, sxy0-sxy2, rgb0-rgb2, otz, flag */
static void nclip_color3(CPU *c, u32 light)
{
    load_v3(ARG(0), ARG(1), ARG(2));
    cmd(RTPT);
    if (!nclip(c, ARG(14))) {
        put(0, MEM_LW(ARG(3))); /* the PS1 code has already begun to load the normals */
        return;
    }
    load_v3(ARG(3), ARG(4), ARG(5));
    put(RGBC, MEM_LW(ARG(6)));
    cmd(light);
    for (int i = 0; i < 3; i++)
        store(ARG(7 + i), SXY0 + i);
    for (int i = 0; i < 3; i++)
        store(ARG(10 + i), RGB0 + i);
    cmd(AVSZ3);
    store(ARG(13), OTZ);
}

void ovr_RotAverageNclipColorCol3(CPU *c) { nclip_color3(c, NCCT); }
void ovr_RotAverageNclipColorDpq3(CPU *c) { nclip_color3(c, NCDT); }

/* the same with fog worked out for each corner */
void ovr_RotAverageNclipColorDpq3_1(CPU *c)
{
    u32 fog[3];
    for (int i = 0; i < 3; i++) {
        load_v(0, ARG(i));
        cmd(RTPS);
        fog[i] = get(IR0);
    }
    if (!nclip(c, ARG(14)))
        return;
    for (int i = 0; i < 3; i++) {
        load_v(0, ARG(3 + i));
        if (i == 0)
            put(RGBC, MEM_LW(ARG(6)));
        put(IR0, fog[i]);
        cmd(NCDS);
        store(ARG(7 + i), SXY0 + i);
        store(ARG(10 + i), RGB2);
    }
    cmd(AVSZ3);
    store(ARG(13), OTZ);
}

/* ---- models --------------------------------------------------------------
 * GsTMDfast...: draw n faces of one kind from a model (TMD) into the ordering table. The PS1 has
 * one hand-written function for each kind of face; here they share one.
 *
 * A face in a model: one word (the last byte is the GPU code), a texture word for each corner,
 * the colour(s), then 16-bit numbers of vertices (and normals, if the face is lit).
 * A face for the GPU: link, then colour, position and texture word of each corner; a flat face
 * has a colour only at its first corner. */
#define GS_SEMI_TRANS 0x8005A7A8u /* libgs: draw see-through */
enum { FLAT = 0, LIT = 1, SMOOTH = 2, TEX = 4 };
enum { NCCS = 0x108041B };

static u32 tmd_faces(int kind, int corners, u32 face, u32 verts, u32 norms, u32 out, u32 n, int shift, u32 ot)
{
    int lit = kind & LIT, smooth = kind & SMOOTH, tex = kind & TEX;
    u32 table = MEM_LW(ot + 4), z_start = MEM_LW(ot + 8), semi = MEM_LW(GS_SEMI_TRANS);
    /* where things are in a face of the model */
    int colors = lit ? !tex : smooth ? corners : 1;
    int color_at = tex ? 4 + 4 * 4 : 4, index_at = color_at + 4 * colors;
    int indices = lit ? smooth ? 2 * corners : corners + 1 : corners;
    int face_size = index_at + ((indices + 1) & ~1) * 2;
    int first_vert = index_at + (lit ? 2 : 0), vert_step = lit && smooth ? 4 : 2;
    /* ... and in the packet */
    int xy_step = 4 + (smooth ? 4 : 0) + (tex ? 4 : 0);
    int size = 8 + (corners - 1) * xy_step + 4 + (tex ? 4 : 0);
#define VERT(i) (verts + 8 * (MEM_LH(face + first_vert + (i) * vert_step) & 0xFFFF))
#define NORM(i) (norms + 8 * (MEM_LH(face + index_at + (i) * vert_step) & 0xFFFF))

    for (; n; n--, face += face_size) {
        u32 color, z, link;
        load_v3(VERT(0), VERT(1), VERT(2));
        cmd(RTPT);
        if ((s32)getc_(C_FLAG) < 0)
            continue;
        cmd(NCLIP);
        if (corners == 4)
            load_v(0, VERT(3));
        if ((s32)get(MAC0) <= 0)
            continue;
        for (int i = 0; i < 3; i++)
            store(out + 8 + i * xy_step, SXY0 + i);
        if (corners == 4) {
            cmd(RTPS);
            if (lit && smooth) {
                load_v(1, NORM(1));
                load_v(2, NORM(2));
            }
            if ((s32)getc_(C_FLAG) < 0)
                continue;
            store(out + 8 + 3 * xy_step, SXY2);
        }
        cmd(corners == 4 ? AVSZ4 : AVSZ3);
        z = get(OTZ);

        /* colour, with the GPU code in the last byte */
        if (tex) {
            u32 code = (MEM_LB(face + 3) & 0xFF) | semi << 1;
            color = lit ? code << 24 | 0x808080 : (code & ~1) << 24 | (MEM_LW(face + color_at) & 0xFFFFFF);
            for (int i = 0; i < corners; i++)
                MEM_SW(out + 12 + i * xy_step, MEM_LW(face + 4 + 4 * i));
        } else
            color = MEM_LW(face + color_at) | semi << 25;
        if (lit) {
            put(RGBC, color);
            load_v(0, NORM(smooth ? 3 : 0));
            cmd(NCCS);
            if (smooth) {
                store(out + 4 + 3 * xy_step, RGB2);
                load_v(0, NORM(0));
                cmd(NCCT);
                for (int i = 0; i < 3; i++)
                    store(out + 4 + i * xy_step, RGB0 + i);
            } else
                store(out + 4, RGB2);
        } else {
            MEM_SW(out + 4, color);
            for (int i = 1; smooth && i < corners; i++)
                MEM_SW(out + 4 + i * xy_step, MEM_LW(face + color_at + 4 * i));
        }

        link = table + 4 * (((z - z_start) >> (shift & 31)) & 0xFFFF);
        z = MEM_LW(link);
        MEM_SW(out, (u32)(size / 4 - 1) << 24 | (z & 0xFFFFFF));
        MEM_SW(link, (z & 0xFF000000) | (out & 0xFFFFFF));
        out += size;
    }
#undef VERT
#undef NORM
    return out;
}

/* faces, vertices, [normals,] packets, number of faces, shift, ordering table */
#define TMD_FLAT(name, kind, corners) void ovr_GsTMDfast##name(CPU *c) \
    { RET(tmd_faces(kind, corners, ARG(0), ARG(1), 0, ARG(2), ARG(3), ARG(4), ARG(5))); }
#define TMD_LIT(name, kind, corners) void ovr_GsTMDfast##name(CPU *c) \
    { RET(tmd_faces((kind) | LIT, corners, ARG(0), ARG(1), ARG(2), ARG(3), ARG(4), ARG(5), ARG(6))); }
TMD_FLAT(NF3, FLAT, 3)
TMD_FLAT(NF4, FLAT, 4)
TMD_FLAT(NG3, SMOOTH, 3)
TMD_FLAT(NG4, SMOOTH, 4)
TMD_FLAT(TNF4, TEX, 4)
TMD_FLAT(TNG4, TEX | SMOOTH, 4)
TMD_LIT(F4L, FLAT, 4)
TMD_LIT(G4L, SMOOTH, 4)
TMD_LIT(TF4L, TEX, 4)
TMD_LIT(TG4L, TEX | SMOOTH, 4)
