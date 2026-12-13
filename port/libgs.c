/* libgs for the PC: PsyQ's library for models, cameras and lights: all functions the game calls. The library's
 * variables stay where the PS1 program has them, because the game reads some of them itself.
 * Listed in overrides.txt; tools/port/gtetest.sh compares them with the original code. */
#include "runtime.h"
#include <stdio.h>
#include <string.h>

#define ARG(n) ((n) < 4 ? c->r[4 + (n)] : MEM_LW(c->r[29] + 4 * (n)))
#define SARG(n) ((s32)ARG(n))
#define RET(v) (c->r[2] = (u32)(v))

/* the library's variables */
enum {
    GS_LIGHT_WS = 0x80058B30u,    /* GsLIGHTWSMATRIX: directions of the 3 lights */
    GS_LIGHT_COLOR = 0x80058C20u, /* their colours */
    GS_IDENTITY2 = 0x80058AE0u,   /* GsIDMATRIX2: identity with the screen's proportions */
    GS_IDENTITY = 0x80058E20u,    /* GsIDMATRIX */
    GS_VIEW = 0x80058EE0u,        /* GsWSMATRIX: the camera */
    GS_LIGHT_MODE = 0x8005AB18u,
    GS_COORD_LIST = 0x8005AA98u,
    GS_FRAME = 0x8005AB38u,       /* PSDCNT: counts the frames */
    GS_ACTIVE = 0x8005AB3Cu,      /* PSDIDX: which of the 2 pictures is being drawn */
    GS_GPU_OFFSET = 0x8005AB44u,  /* the GPU moves the picture into place, not the GTE */
    GS_BUFFER = 0x80058030u,      /* PSDOFSX, PSDOFSY: x, x, y, y of the 2 pictures in VRAM */
    GS_BUFFER2 = 0x8005805Cu,     /* PSDBASEX, PSDBASEY: the same for packets with an offset */
    GS_CENTER = 0x80058AC8u,      /* POSITION: x, y */
    GS_DRAWENV = 0x80058BA0u,
    GS_DISPENV = 0x80058C00u,
    GS_OFFSET = 0x80058C18u,      /* GsORGOFSX, Y: what the GTE adds */
    GS_WIDTH = 0x80058E10u,
    GS_HEIGHT = 0x80058E18u,
    GS_IDENTITY3 = 0x80058F48u,   /* the start of the camera: pixels are not square */
    GS_CLIP = 0x80058F70u,        /* x, y, w, h */
    GS_CLEAR = 0x80054C20u,       /* the 2 packets that clear the pictures */
    GS_WORK = 0x80058ACCu,        /* GsOUT_PACKET_P: where the next packet goes */
    GS_3D_A = 0x8005AB24u, GS_3D_B = 0x80058F44u, /* set by GsInit3D */
    VIDEO_MODE = 0x8004F3B4u,     /* libetc: 1 = PAL */
};
/* a matrix: 3x3 numbers, then the move */
enum { MAT_T = 20, MAT_SIZE = 32 };
/* GsCOORDINATE2 */
enum { CO_FLAG = 0, CO_LOCAL = 4, CO_WORLD = 36, CO_PARENT = 72, CO_CHILD = 76 };

/* libgte.c */
#define LIB(name) void ovr_##name(CPU *c)
LIB(SetRotMatrix); LIB(SetTransMatrix); LIB(SetLightMatrix); LIB(SetColorMatrix); LIB(PushMatrix);
LIB(PopMatrix); LIB(MulMatrix); LIB(MulMatrix2); LIB(ApplyMatrixLV); LIB(ScaleMatrix); LIB(SquareRoot0);
LIB(SetGeomScreen); LIB(SetDQA); LIB(SetDQB); LIB(SetFarColor); LIB(SetBackColor);
LIB(SetGeomOffset); LIB(TransposeMatrix); LIB(rsin); LIB(rcos); LIB(csqrt); LIB(Lzc);
/* libgpu.c */
LIB(DrawOTag); LIB(ClearOTagR); LIB(ResetGraph); LIB(PutDrawEnv); LIB(PutDispEnv); LIB(SetDispMask);

static u32 lib(void (*f)(CPU *), u32 a, u32 b, u32 d)
{
    CPU t;
    t.r[4] = a;
    t.r[5] = b;
    t.r[6] = d;
    f(&t);
    return t.r[2];
}
#define HOST(p) ((u32)(uintptr_t)(p)) /* static data of the program can be used like PS1 memory */

static void copy_matrix(u32 to, u32 from)
{
    for (int i = 0; i < MAT_SIZE; i += 4)
        MEM_SW(to + i, MEM_LW(from + i));
}

/* ---- matrices ------------------------------------------------------------ */
/* a * b, with the moves; the result goes to a or to b */
static void mul_coord(u32 a, u32 b, u32 out)
{
    static s32 t[3];
    lib(ovr_ApplyMatrixLV, a, b + MAT_T, HOST(t));
    lib(out == a ? ovr_MulMatrix : ovr_MulMatrix2, a, b, 0);
    for (int i = 0; i < 3; i++)
        MEM_SW(out + MAT_T + 4 * i, t[i] + MEM_LW(a + MAT_T + 4 * i));
}

void ovr_GsSetLsMatrix(CPU *c)
{
    lib(ovr_SetRotMatrix, ARG(0), 0, 0);
    lib(ovr_SetTransMatrix, ARG(0), 0, 0);
}

void ovr_GsInitCoordinate2(CPU *c) /* parent, coordinate system */
{
    u32 parent = ARG(0), co = ARG(1);
    copy_matrix(co + CO_LOCAL, GS_IDENTITY);
    MEM_SW(co + CO_PARENT, parent);
    MEM_SW(co + CO_FLAG, 0);
    if (parent > 1)
        MEM_SW(parent + CO_CHILD, co);
}

/* The matrix from a coordinate system to the world. Each one keeps its result (CO_WORLD) and the
 * frame it was made in (CO_FLAG; 0 = the game has moved it), so only what changed is worked out. */
static void local_to_world(u32 co, u32 out)
{
    u32 frame = MEM_LW(GS_FRAME);
    int n = 0, changed = -1;
    for (;; n++) {
        u32 flag = MEM_LW(co + CO_FLAG), parent = MEM_LW(co + CO_PARENT);
        MEM_SW(GS_COORD_LIST + 4 * n, co);
        if (!parent) {
            if (flag == frame || flag == 0) {
                copy_matrix(co + CO_WORLD, co + CO_LOCAL);
                copy_matrix(out, co + CO_WORLD);
                MEM_SW(co + CO_FLAG, frame);
            } else { /* go on from the topmost one that has changed */
                n = changed + 1;
                copy_matrix(out, MEM_LW(GS_COORD_LIST + 4 * n) + CO_WORLD);
            }
            break;
        }
        if (flag == frame) {
            copy_matrix(out, co + CO_WORLD);
            break;
        }
        if (flag == 0)
            changed = n;
        co = parent;
    }
    while (n-- > 0) {
        co = MEM_LW(GS_COORD_LIST + 4 * n);
        mul_coord(out, co + CO_LOCAL, out);
        copy_matrix(co + CO_WORLD, out);
        MEM_SW(co + CO_FLAG, frame);
    }
}

void ovr_GsGetLw(CPU *c) /* to the world */
{
    local_to_world(ARG(0), ARG(1));
}

void ovr_GsGetLs(CPU *c) /* to the screen */
{
    local_to_world(ARG(0), ARG(1));
    mul_coord(GS_VIEW, ARG(1), ARG(1));
}

void ovr_GsGetLws(CPU *c) /* both */
{
    local_to_world(ARG(0), ARG(1));
    copy_matrix(ARG(2), ARG(1));
    mul_coord(GS_VIEW, ARG(2), ARG(2));
}

void ovr_GsScaleScreen(CPU *c)
{
    static s32 size[3];
    for (int i = 0; i < 3; i++)
        size[i] = (s16)MEM_LH(ARG(0) + 2 * i);
    copy_matrix(GS_VIEW, GS_IDENTITY2);
    lib(ovr_ScaleMatrix, GS_VIEW, HOST(size), 0);
    for (int i = 0; i < 3; i++)
        MEM_SW(GS_VIEW + MAT_T + 4 * i, (s32)(MEM_LW(GS_VIEW + MAT_T + 4 * i) * (u32)size[i]) / 4096);
}

/* ---- camera -------------------------------------------------------------- */
enum { VIEW_AT = 0, VIEW_TO = 12, VIEW_ROLL = 24, VIEW_PARENT = 28 }; /* GsRVIEW2 */

static s32 square_root(u32 v) { return (s32)lib(ovr_SquareRoot0, v, 0, 0); }

static s32 divide(s32 a, s32 b) /* with the PS1's results for x / 0 */
{
    CPU t;
    rt_div(&t, (u32)a, (u32)b);
    return (s32)t.lo;
}

/* camera = camera * a turn around the axis */
static void turn(char axis, s32 sine, s32 cosine)
{
    static s16 m[MAT_SIZE / 2];
    s16 s = (s16)sine, c = (s16)cosine;
    memset(m, 0, sizeof m);
    m[0] = m[4] = m[8] = 4096;
    if (axis == 'x') {
        m[4] = m[8] = c;
        m[5] = -s;
        m[7] = s;
    } else if (axis == 'y') {
        m[0] = m[8] = c;
        m[2] = s;
        m[6] = -s;
    } else {
        m[0] = m[4] = c;
        m[1] = -s;
        m[3] = s;
    }
    lib(ovr_MulMatrix, GS_VIEW, HOST(m), 0);
}

static void start_view(u32 view)
{
    s32 roll = -(s32)MEM_LW(view + VIEW_ROLL); /* in degrees * 4096 */
    s32 cosine = (s32)lib(ovr_rcos, roll / 360, 0, 0), sine = (s32)lib(ovr_rsin, roll / 360, 0, 0);
    copy_matrix(GS_VIEW, GS_IDENTITY3);
    if (roll)
        turn('z', sine, cosine);
}

static void finish_view(u32 view)
{
    static s32 at[3];
    static u32 parent[MAT_SIZE / 4], back[MAT_SIZE / 4];
    for (int i = 0; i < 3; i++)
        at[i] = -(s32)MEM_LW(view + VIEW_AT + 4 * i);
    lib(ovr_ApplyMatrixLV, GS_VIEW, HOST(at), GS_VIEW + MAT_T);
    if (MEM_LW(view + VIEW_PARENT)) { /* the camera is fixed to something */
        local_to_world(MEM_LW(view + VIEW_PARENT), HOST(parent));
        lib(ovr_TransposeMatrix, HOST(parent), HOST(back), 0);
        lib(ovr_ApplyMatrixLV, HOST(back), HOST(parent) + MAT_T, HOST(at));
        for (int i = 0; i < 3; i++)
            back[MAT_T / 4 + i] = -(u32)at[i];
        mul_coord(GS_VIEW, HOST(back), HOST(back));
        copy_matrix(GS_VIEW, HOST(back));
    }
    copy_matrix(GS_IDENTITY2, GS_VIEW);
}

/* Both return 1 if the camera looks at the place where it is */
void ovr_GsSetRefView2(CPU *c)
{
    u32 view = ARG(0);
    s32 v[6], d[3], max = 0, length, flat;
    int bits = 0;
    start_view(view);
    for (int i = 0; i < 6; i++) {
        v[i] = (s32)MEM_LW(view + 4 * i);
        s32 size = v[i] < 0 ? (s32)-(u32)v[i] : v[i];
        if (i == 0 || size > max)
            max = size;
    }
    for (; max > 0; max >>= 1)
        bits++;
    for (int i = 0; i < 6 && bits >= 16; i++) /* 15 bits, so that the squares fit */
        v[i] >>= bits - 15;
    for (int i = 0; i < 3; i++)
        d[i] = v[3 + i] - v[i];
    length = square_root((u32)d[0] * d[0] + (u32)d[1] * d[1] + (u32)d[2] * d[2]);
    if (!length) {
        RET(1);
        return;
    }
    flat = square_root((u32)d[0] * d[0] + (u32)d[2] * d[2]);
    turn('x', -divide(-d[1] * 4096, length), divide(flat << 12, length));
    if (flat)
        turn('y', -divide(d[0] * 4096, flat), divide(d[2] * 4096, flat));
    finish_view(view);
    RET(0);
}

/* 4096 * d / the square root of sum (sum is at least d * d) */
static s32 part(u32 d, u32 sum)
{
    u32 square = d * d, zeros = lib(ovr_Lzc, square, 0, 0);
    if (zeros > 12)
        return divide((s32)(d << 12), square_root(sum));
    CPU t;
    rt_divu(&t, square << zeros, sum >> (12 - zeros));
    s32 root = (s32)lib(ovr_csqrt, t.lo, 0, 0);
    return (s32)d < 0 ? -root : root;
}

void ovr_GsSetRefView2L(CPU *c) /* more exact: no bits are dropped */
{
    u32 view = ARG(0), d[3], sum, flat, zeros;
    s32 cosine;
    start_view(view);
    for (int i = 0; i < 3; i++)
        d[i] = MEM_LW(view + VIEW_TO + 4 * i) - MEM_LW(view + VIEW_AT + 4 * i);
    flat = d[0] * d[0] + d[2] * d[2];
    sum = flat + d[1] * d[1];
    if (!sum) {
        RET(1);
        return;
    }
    zeros = lib(ovr_Lzc, flat, 0, 0);
    if (zeros > 12) {
        s32 root = square_root(flat);
        cosine = divide(root << 12, square_root(sum));
    } else {
        CPU t;
        rt_divu(&t, flat << zeros, sum >> (12 - zeros));
        cosine = (s32)lib(ovr_csqrt, t.lo, 0, 0);
    }
    turn('x', -part(-d[1], sum), cosine);
    if (flat) {
        s32 sine = -part(d[0], flat);
        turn('y', sine, part(d[2], flat));
    }
    finish_view(view);
    RET(0);
}

/* ---- lights -------------------------------------------------------------- */
void ovr_GsSetLightMatrix(CPU *c)
{
    static u32 m[MAT_SIZE / 4];
    copy_matrix(HOST(m), GS_LIGHT_WS);
    lib(ovr_PushMatrix, 0, 0, 0);
    lib(ovr_MulMatrix, HOST(m), ARG(0), 0);
    lib(ovr_PopMatrix, 0, 0, 0);
    lib(ovr_SetLightMatrix, HOST(m), 0, 0);
}

void ovr_GsSetFlatLight(CPU *c) /* number 0-2, light: direction x, y, z and colour r, g, b */
{
    u32 id = ARG(0), light = ARG(1), sum = 0;
    s32 length;
    for (int i = 0; i < 3; i++)
        sum += MEM_LW(light + 4 * i) * MEM_LW(light + 4 * i);
    length = (s32)lib(ovr_SquareRoot0, sum, 0, 0);
    if (!length) {
        RET(-1);
        return;
    }
    for (int i = 0; id < 3 && i < 3; i++) {
        CPU t;
        rt_div(&t, -MEM_LW(light + 4 * i) << 12, length);
        MEM_SH(GS_LIGHT_WS + 6 * id + 2 * i, t.lo);
        MEM_SH(GS_LIGHT_COLOR + 6 * i + 2 * id, ((s32)(MEM_LB(light + 12 + i) & 0xFF) << 12) / 255);
    }
    lib(ovr_SetColorMatrix, GS_LIGHT_COLOR, 0, 0);
    RET(0);
}

void ovr_GsSetLightMode(CPU *c)
{
    if (ARG(0) <= 3)
        MEM_SW(GS_LIGHT_MODE, ARG(0));
    else
        printf("GsSetLightMode: no mode %d\n", SARG(0));
}

void ovr_GsSetFogParam(CPU *c)
{
    u32 fog = ARG(0);
    lib(ovr_SetDQA, (s16)MEM_LH(fog), 0, 0);
    lib(ovr_SetDQB, MEM_LW(fog + 4), 0, 0);
    lib(ovr_SetFarColor, MEM_LB(fog + 8) & 0xFF, MEM_LB(fog + 9) & 0xFF, MEM_LB(fog + 10) & 0xFF);
}

void ovr_GsSetAmbient(CPU *c)
{
    lib(ovr_SetBackColor, SARG(0) >> 4, SARG(1) >> 4, SARG(2) >> 4);
}

/* ---- screen -------------------------------------------------------------- */
enum { ENV_OFS = 8, ENV_TW = 12, ENV_TPAGE = 20, ENV_DTD = 22, ENV_DFE = 23, ENV_ISBG = 24 }; /* DRAWENV */
enum { DISP_SCREEN = 8, DISP_INTER = 16, DISP_RGB24 = 17, DISP_PAD = 18 }; /* DISPENV */

/* where the picture that is being drawn (or the other one) is in VRAM */
static s16 buffer_x(int other) { return (s16)MEM_LH(GS_BUFFER + 2 * ((MEM_LH(GS_ACTIVE) & 0xFFFF ? 1 : 0) ^ other)); }
static s16 buffer_y(int other) { return (s16)MEM_LH(GS_BUFFER + 4 + 2 * ((MEM_LH(GS_ACTIVE) & 0xFFFF ? 1 : 0) ^ other)); }

static void set_clip(u32 x, u32 y, u32 w, u32 h) /* GsSetDrawBuffClip */
{
    MEM_SH(GS_DRAWENV, x + buffer_x(0));
    MEM_SH(GS_DRAWENV + 2, y + buffer_y(0));
    MEM_SH(GS_DRAWENV + 4, w);
    MEM_SH(GS_DRAWENV + 6, h);
    lib(ovr_PutDrawEnv, GS_DRAWENV, 0, 0);
}

static void set_offset(s32 x, s32 y) /* GsSetDrawBuffOffset */
{
    int gte = !(MEM_LH(GS_GPU_OFFSET) & 0xFFFF);
    x += buffer_x(gte); /* the GTE is set up for the other picture, as in the original */
    y += buffer_y(gte);
    if (!gte) {
        MEM_SW(GS_OFFSET, 0);
        MEM_SH(GS_DRAWENV + ENV_OFS, x);
        MEM_SH(GS_DRAWENV + ENV_OFS + 2, y);
        lib(ovr_PutDrawEnv, GS_DRAWENV, 0, 0);
    } else {
        lib(ovr_SetGeomOffset, x, y, 0);
        MEM_SH(GS_OFFSET, x);
        MEM_SH(GS_OFFSET + 2, y);
    }
}

static void buffer_changed(void)
{
    set_clip(MEM_LH(GS_CLIP), MEM_LH(GS_CLIP + 2), MEM_LH(GS_CLIP + 4), MEM_LH(GS_CLIP + 6));
    set_offset((s16)MEM_LH(GS_CENTER), (s16)MEM_LH(GS_CENTER + 2));
}

void ovr_func_8001F824(CPU *c) /* InitGeom, without its patch of the PS1's system */
{
    static const s32 start[7] = { 0, 0, 1000, -4194, 0x1400000, 341, 256 }; /* ofx ofy h dqa dqb zsf3 zsf4 */
    for (int i = 0; i < 7; i++)
        gte_write_ctrl(c, 24 + i, (u32)start[i]);
}

/* width, height, mode (1 interlace, 4 the GPU adds the offset, bits 4-5 how to reset), dither, 24 bit */
void ovr_GsInitGraph(CPU *c)
{
    u32 w = ARG(0) & 0xFFFF, h = ARG(1) & 0xFFFF, mode = ARG(2), dither = ARG(3), rgb24 = ARG(4);
    lib(ovr_ResetGraph, (mode >> 4 & 3) == 3 ? 3 : 0, 0, 0);

    for (int i = ENV_OFS; i < ENV_TPAGE; i += 2)
        MEM_SH(GS_DRAWENV + i, 0);
    MEM_SH(GS_DRAWENV + ENV_TPAGE, 0);
    MEM_SB(GS_DRAWENV + ENV_DTD, dither);
    MEM_SB(GS_DRAWENV + ENV_DFE, 0);
    MEM_SB(GS_DRAWENV + ENV_ISBG, 0);
    lib(ovr_PutDrawEnv, GS_DRAWENV, 0, 0);
    for (int i = 0; i < DISP_INTER; i += 2)
        MEM_SH(GS_DISPENV + i, i == 4 ? w : i == 6 ? h : 0);
    if (MEM_LW(VIDEO_MODE) == 1) {
        MEM_SH(GS_DISPENV + DISP_SCREEN + 2, 24);
        MEM_SB(GS_DISPENV + DISP_PAD, 1);
    }
    MEM_SB(GS_DISPENV + DISP_INTER, mode & 1);
    MEM_SB(GS_DISPENV + DISP_RGB24, rgb24);
    MEM_SH(GS_GPU_OFFSET, mode & 4);
    lib(ovr_PutDispEnv, GS_DISPENV, 0, 0);

    ovr_func_8001F824(c);
    lib(ovr_SetFarColor, 0, 0, 0);
    MEM_SW(GS_OFFSET, 0);
    MEM_SH(GS_ACTIVE, 0);

    MEM_SW(GS_WIDTH, w);
    MEM_SW(GS_HEIGHT, h);
    for (int i = 0; i < 9; i++)
        MEM_SH(GS_IDENTITY + 2 * i, i % 4 ? 0 : 4096);
    for (int i = MAT_T; i < MAT_SIZE; i += 4)
        MEM_SW(GS_IDENTITY + i, 0);
    copy_matrix(GS_IDENTITY3, GS_IDENTITY);
    MEM_SH(GS_IDENTITY3 + 8, divide((s32)(h << 14), (s32)w) / 3); /* a 4:3 screen */
    copy_matrix(GS_LIGHT_WS, GS_IDENTITY);
    for (int i = 0; i < 3; i++)
        MEM_SH(GS_LIGHT_WS + 8 * i, 0);
    copy_matrix(GS_LIGHT_COLOR, GS_LIGHT_WS);
    MEM_SW(GS_BUFFER2, 0);
    MEM_SW(GS_BUFFER2 + 4, 0);
    MEM_SW(GS_CENTER, 0);
    MEM_SW(GS_CLIP, 0);
    MEM_SH(GS_CLIP + 4, w);
    MEM_SH(GS_CLIP + 6, h);
    for (int i = 0; i < 2; i++) { /* length 3 words, GPU command 2: fill */
        MEM_SB(GS_CLEAR + 16 * i + 3, 3);
        MEM_SB(GS_CLEAR + 16 * i + 7, 2);
    }
    MEM_SW(GS_FRAME, 1);
    buffer_changed();
}

void ovr_GsInit3D(CPU *c)
{
    (void)c;
    MEM_SH(GS_CENTER, (s32)MEM_LW(GS_WIDTH) / 2);
    MEM_SH(GS_CENTER + 2, (s32)MEM_LW(GS_HEIGHT) / 2);
    set_offset((s16)MEM_LH(GS_CENTER), (s16)MEM_LH(GS_CENTER + 2));
    MEM_SW(GS_3D_A, 10);
    MEM_SW(GS_LIGHT_MODE, 0);
    MEM_SW(GS_3D_B, 0x3FFF);
}

void ovr_GsDefDispBuff(CPU *c) /* x, y of the first picture, x, y of the second */
{
    for (int i = 0; i < 4; i++) {
        u32 at = 2 * (i >> 1) + 4 * (i & 1);
        MEM_SH(GS_BUFFER + at, ARG(i));
        MEM_SH(GS_BUFFER2 + at, MEM_LH(GS_GPU_OFFSET) & 0xFFFF ? 0 : ARG(i));
    }
    buffer_changed();
}

void ovr_GsSwapDispBuff(CPU *c) /* show the finished picture, draw into the other */
{
    (void)c;
    MEM_SH(GS_DISPENV, buffer_x(0));
    MEM_SH(GS_DISPENV + 2, buffer_y(0));
    lib(ovr_PutDispEnv, GS_DISPENV, 0, 0);
    lib(ovr_SetDispMask, 1, 0, 0);
    MEM_SW(GS_FRAME, MEM_LW(GS_FRAME) == 0xFFFFFFFFu ? 1 : MEM_LW(GS_FRAME) + 1); /* 0 = "changed" */
    MEM_SH(GS_ACTIVE, !(MEM_LH(GS_ACTIVE) & 0xFFFF));
    buffer_changed();
}

void ovr_GsSetOffset(CPU *c) { set_offset(SARG(0), SARG(1)); }

void ovr_GsSetClip(CPU *c)
{
    u32 r = ARG(0);
    set_clip(MEM_LH(r), MEM_LH(r + 2), MEM_LH(r + 4), MEM_LH(r + 6));
}

void ovr_GsSortClear(CPU *c) /* r, g, b, ordering table */
{
    u32 packet = GS_CLEAR + 16 * (s16)MEM_LH(GS_ACTIVE), tag = MEM_LW(ARG(3) + 16);
    s32 w = (s32)MEM_LW(GS_WIDTH);
    for (int i = 0; i < 3; i++)
        MEM_SB(packet + 4 + i, ARG(i));
    MEM_SH(packet + 8, buffer_x(0));
    MEM_SH(packet + 10, buffer_y(0));
    MEM_SH(packet + 12, MEM_LB(GS_DISPENV + DISP_RGB24) & 0xFF ? w * 3 / 2 : w);
    MEM_SH(packet + 14, MEM_LW(GS_HEIGHT));
    MEM_SW(packet, (MEM_LW(packet) & 0xFF000000u) | (MEM_LW(tag) & 0xFFFFFF));
    MEM_SW(tag, (MEM_LW(tag) & 0xFF000000u) | (packet & 0xFFFFFF));
}

/* ---- ordering table, frames ---------------------------------------------- */
void ovr_GsClearOt(CPU *c) /* offset, point, table: length (2^n), entries, offset, point, end */
{
    u32 ot = ARG(2), entries = MEM_LW(ot + 4), n = 1u << (MEM_LW(ot) & 31);
    MEM_SW(ot + 8, ARG(0) & 0xFFFF);
    MEM_SW(ot + 12, ARG(1) & 0xFFFF);
    MEM_SW(ot + 16, entries + 4 * n - 4);
    lib(ovr_ClearOTagR, entries, n, 0);
}

void ovr_GsGetActiveBuff(CPU *c) { RET((s16)MEM_LH(GS_ACTIVE)); }

/* ---- models -------------------------------------------------------------- */
void ovr_GsMapModelingData(CPU *c) /* offsets in a TMD become addresses, once */
{
    u32 tmd = ARG(0), flags = MEM_LW(tmd), base = tmd + 8;
    if (flags & 1)
        return;
    MEM_SW(tmd, flags | 1);
    for (s32 i = 0, n = (s32)MEM_LW(tmd + 4); i < n; i++)
        for (int j = 0; j <= 16; j += 8)
            MEM_SW(base + 28 * i + j, MEM_LW(base + 28 * i + j) + base);
}

void ovr_GsLinkObject3(CPU *c) /* PMD, object handlers; the result is the number of objects */
{
    u32 pmd = ARG(0), object = ARG(1), packets = pmd + (MEM_LW(pmd + 8) & ~3u), at = pmd + 16;
    s32 n = (s32)MEM_LW(pmd + 12);
    for (s32 i = 0; i < n; i++, object += 24) {
        s32 pointers = (s32)MEM_LW(at);
        MEM_SW(object + 8, pmd);
        MEM_SW(object + 16, packets);
        MEM_SW(object + 12, at);
        at += 4 + 4 * (pointers > 0 ? pointers : 0);
    }
    RET(n);
}

/* size of a face in a TMD, by its GPU code (without the see-through bit) and flags */
static int face_size(u32 code, u32 flags)
{
    static const u8 size[2][32] = { /* one colour; a colour for each corner (flag 4) */
        { 16, 16, 0, 0, 24, 28, 0, 0, 20, 16, 0, 0, 32, 32, 0, 0, 20, 24, 0, 0, 28, 36, 0, 0, 24, 28, 0, 0, 36, 44 },
        { 24, 16, 0, 0, 24, 28, 0, 0, 32, 16, 0, 0, 32, 32, 0, 0, 28, 24, 0, 0, 28, 36, 0, 0, 36, 28, 0, 0, 36, 44 },
    };
    return code >= 0x20 && code < 0x40 ? size[flags >> 2 & 1][code - 0x20] : 0;
}

/* TMD, object handler, object number. The faces are counted in groups of one kind; the number is
 * written into the first face of each group, for the drawing functions. */
void ovr_GsLinkObject4(CPU *c)
{
    u32 object = ARG(0) + 28 * ARG(2), face = MEM_LW(object + 16), n = MEM_LW(object + 20);
    u32 group = face, count = 0, last = 0;
    MEM_SW(ARG(1) + 8, object);
    for (; n; n--, count++) {
        u32 kind = MEM_LW(face) >> 16; /* code and flags */
        if (last >> 8 && kind != last) {
            MEM_SH(group, count);
            count = 0;
            group = face;
        }
        last = kind;
        if (!face_size(kind >> 8 & 0xFD, kind))
            printf("GsLinkObject4: unknown face %02x\n", kind >> 8);
        face += face_size(kind >> 8 & 0xFD, kind);
    }
    MEM_SH(group, count);
}

/* ---- ready-made packets (PMD) -------------------------------------------- */
/* A face has its GPU packet twice (one for each picture), then its corners, or with "shared" where
 * they are in the object's list. Only the places on the screen are filled in. */
static void sort_faces(u32 group, u32 corners, u32 ot, u32 shift, int second, int both_sides)
{
    static const u8 bytes[8] = { 32, 40, 40, 52, 20, 24, 28, 36 }; /* FT3 FT4 GT3 GT4 F3 F4 G3 G4 */
    static const u8 step[8] = { 8, 8, 12, 12, 4, 4, 8, 8 };        /* from corner to corner */
    u32 kind = MEM_LH(group + 2) & 7, size = bytes[kind], n = kind & 1 ? 4 : 3;
    int shared = (MEM_LH(group + 2) & 8) != 0, textured = kind < 4;
    s32 count = MEM_LH(group) & 0xFFFF;
    u32 face = group + 4;
    do {
        u32 at[4], packet = face + (second ? size : 0), place;
        for (u32 i = 0; i < n; i++)
            at[i] = shared ? corners + MEM_LW(face + 2 * size + 4 * i) : face + 2 * size + 8 * i;
        face += 2 * size + (shared ? 4 : 8) * n;
        for (int i = 0; i < 6; i++)
            gte_write_data((CPU *)0, i, MEM_LW(at[i / 2] + 4 * (i & 1)));
        gte_command((CPU *)0, 0x0280030); /* RTPT */
        if (gte_read_ctrl((CPU *)0, 31) & 0x60000)
            continue; /* too near or too far */
        if (textured || !both_sides) {
            gte_command((CPU *)0, 0x1400006); /* NCLIP */
            s32 area = (s32)gte_read_data((CPU *)0, 24);
            if (both_sides ? area == 0 : area <= 0)
                continue;
        }
        for (int i = 0; i < 3; i++)
            MEM_SW(packet + 8 + step[kind] * i, gte_read_data((CPU *)0, 12 + i));
        if (n == 4) {
            gte_write_data((CPU *)0, 0, MEM_LW(at[3]));
            gte_write_data((CPU *)0, 1, MEM_LW(at[3] + 4));
            gte_command((CPU *)0, 0x0180001); /* RTPS */
            MEM_SW(packet + 8 + step[kind] * 3, gte_read_data((CPU *)0, 14));
        }
        gte_command((CPU *)0, n == 4 ? 0x168002E : 0x158002D); /* average depth */
        place = ot + ((u32)((s32)gte_read_data((CPU *)0, 7) >> (shift & 31)) << 2);
        MEM_SW(packet, MEM_LW(place) | (size / 4 - 1) << 24);
        MEM_SW(place, packet & 0xFFFFFF);
    } while (--count > 0);
}

void ovr_GsSortObject3(CPU *c) /* object handler, ordering table, shift */
{
    u32 object = ARG(0), attributes = MEM_LW(object), list = MEM_LW(object + 12), n;
    if ((s32)attributes < 0) /* switched off */
        return;
    n = MEM_LW(list);
    for (u32 i = 1; i <= n; i++) {
        u32 group = MEM_LW(object + 8) + (MEM_LW(list + 4 * i) & ~3u);
        sort_faces(group, MEM_LW(object + 16), MEM_LW(ARG(1) + 4), ARG(2), (MEM_LH(GS_ACTIVE) & 0xFFFF) != 0,
                   (MEM_LH(group + 2) & 0x20) || (attributes & 0x100));
    }
}

void ovr_func_8002EE40(CPU *c) { lib(ovr_SetGeomScreen, ARG(0), 0, 0); }         /* GsSetProjection */
void ovr_func_8002F688(CPU *c) { lib(ovr_DrawOTag, MEM_LW(ARG(0) + 16), 0, 0); } /* GsDrawOt */
void ovr_func_8002F750(CPU *c) { MEM_SW(GS_WORK, ARG(0)); }                      /* GsSetWorkBase */

/* ---- reading a model face by face ---------------------------------------- */
enum { TMD_VERTS = 0x80054C0Cu, TMD_NORMS = 0x80054C10u, TMD_FACE = 0x80054C14u, TMD_COUNT = 0x80054C18u };

void ovr_OpenTMD(CPU *c) /* model, object number; the result is the number of faces */
{
    u32 base = ARG(0) + 12, object = base + 28 * ARG(1);
    MEM_SW(TMD_VERTS, base + MEM_LW(object));
    MEM_SW(TMD_NORMS, base + MEM_LW(object + 8));
    MEM_SW(TMD_FACE, base + MEM_LW(object + 16));
    MEM_SW(TMD_COUNT, MEM_LW(object + 20));
    RET(MEM_LW(object + 20));
}

/* TMD_PRIM: header, colours, texture page, palette, texture places, corners, normals, numbers */
enum { TP_RGB = 4, TP_PAGE = 20, TP_CLUT = 22, TP_UV = 24, TP_V = 32, TP_N = 64, TP_VERTS = 96, TP_NORMS = 100,
       TP_VN = 104, TP_NN = 112, TP_SIZE = 120 };

void ovr_ReadTMD(CPU *c) /* the result is 0 for an unknown kind of face */
{
    static const struct {
        u32 header; /* without the see-through bit */
        u8 corners, textured, rgb, rgb_step, v, v_step, n, n_step, size; /* where they are; 0 = none */
    } kinds[16] = {
        { 0x20000304, 3, 0, 4, 0, 10, 2, 8, 0, 16 },   { 0x30000406, 3, 0, 4, 0, 10, 4, 8, 4, 20 },
        { 0x24000507, 3, 1, 0, 0, 18, 2, 16, 0, 24 },  { 0x34000609, 3, 1, 0, 0, 18, 4, 16, 4, 28 },
        { 0x21010304, 3, 0, 4, 0, 8, 2, 0, 0, 16 },    { 0x31010506, 3, 0, 4, 4, 16, 2, 0, 0, 24 },
        { 0x25010607, 3, 1, 16, 0, 20, 2, 0, 0, 28 },  { 0x35010809, 3, 1, 16, 4, 28, 2, 0, 0, 36 },
        { 0x28000405, 4, 0, 4, 0, 10, 2, 8, 0, 20 },   { 0x38000508, 4, 0, 4, 0, 10, 4, 8, 4, 24 },
        { 0x2C000709, 4, 1, 0, 0, 22, 2, 20, 0, 32 },  { 0x3C00080C, 4, 1, 0, 0, 22, 4, 20, 4, 36 },
        { 0x29010305, 4, 0, 4, 0, 8, 2, 0, 0, 16 },    { 0x39010608, 4, 0, 4, 4, 20, 2, 0, 0, 28 },
        { 0x2D010709, 4, 1, 20, 0, 24, 2, 0, 0, 32 },  { 0x3D010A0C, 4, 1, 20, 4, 36, 2, 0, 0, 44 },
    };
    u32 p = ARG(0), face = MEM_LW(TMD_FACE), verts = MEM_LW(TMD_VERTS), norms = MEM_LW(TMD_NORMS);
    int k = 0;
    for (int i = 0; i < TP_SIZE; i += 4)
        MEM_SW(p + i, 0);
    MEM_SW(p, MEM_LW(face));
    while (k < 16 && kinds[k].header != (MEM_LW(face) & 0xFDFFFFFFu))
        k++;
    if (k == 16) {
        printf("ReadTMD: unknown face %08x\n", MEM_LW(face));
        RET(0);
        return;
    }
    if (kinds[k].textured) {
        MEM_SH(p + TP_PAGE, MEM_LH(face + 10));
        MEM_SH(p + TP_CLUT, MEM_LH(face + 6));
    }
    for (int i = 0; i < kinds[k].corners; i++) {
        if (kinds[k].textured)
            MEM_SH(p + TP_UV + 2 * i, MEM_LH(face + 4 + 4 * i));
        for (int j = 0; kinds[k].rgb && j < 3; j++)
            MEM_SB(p + TP_RGB + 4 * i + j, MEM_LB(face + kinds[k].rgb + kinds[k].rgb_step * i + j));
        MEM_SH(p + TP_VN + 2 * i, MEM_LH(face + kinds[k].v + kinds[k].v_step * i));
        if (kinds[k].n)
            MEM_SH(p + TP_NN + 2 * i, MEM_LH(face + kinds[k].n + kinds[k].n_step * i));
    }
    MEM_SW(p + TP_VERTS, verts);
    MEM_SW(p + TP_NORMS, norms);
    for (int i = 0; i < 4; i++) /* corners and normals that are not there have number 0 */
        for (int j = 0; j < 6; j += 2) {
            MEM_SH(p + TP_V + 8 * i + j, MEM_LH(verts + 8 * (MEM_LH(p + TP_VN + 2 * i) & 0xFFFF) + j));
            MEM_SH(p + TP_N + 8 * i + j, MEM_LH(norms + 8 * (MEM_LH(p + TP_NN + 2 * i) & 0xFFFF) + j));
        }
    MEM_SW(TMD_FACE, face + kinds[k].size);
    RET(p);
}
