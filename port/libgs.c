/* libgs for the PC: PsyQ's library for models, cameras and lights: all functions the game calls. The library's
 * variables are among the game's (vars.h), because the game reads some of them itself.
 * Listed in native.txt; tools/port/gtetest.sh compares them with the original code. */
#include "lib.h"
#include "vars.h"
#include <stdio.h>
#include <string.h>

void gpu_note_depth(u32 packet, const u32 *xy, const u16 *z, int n); /* gpu.c */

/* the library's variables */
#define GS_LIGHT_WS MAIN_VAR(0x80058B30u) /* GsLIGHTWSMATRIX: directions of the 3 lights */
#define GS_LIGHT_COLOR MAIN_VAR(0x80058C20u) /* their colours */
#define GS_IDENTITY2 MAIN_VAR(0x80058AE0u) /* GsIDMATRIX2: identity with the screen's proportions */
#define GS_IDENTITY MAIN_VAR(0x80058E20u) /* GsIDMATRIX */
#define GS_VIEW MAIN_VAR(0x80058EE0u) /* GsWSMATRIX: the camera */
#define GS_LIGHT_MODE MAIN_VAR(0x8005AB18u)
#define GS_COORD_LIST MAIN_VAR(0x8005AA98u)
#define GS_FRAME MAIN_VAR(0x8005AB38u) /* PSDCNT: counts the frames */
#define GS_ACTIVE MAIN_VAR(0x8005AB3Cu) /* PSDIDX: which of the 2 pictures is being drawn */
#define GS_GPU_OFFSET MAIN_VAR(0x8005AB44u) /* the GPU moves the picture into place, not the GTE */
#define GS_BUFFER MAIN_VAR(0x80058030u) /* PSDOFSX, PSDOFSY: x, x, y, y of the 2 pictures in VRAM */
#define GS_BUFFER2 MAIN_VAR(0x8005805Cu) /* PSDBASEX, PSDBASEY: the same for packets with an offset */
#define GS_CENTER MAIN_VAR(0x80058AC8u) /* POSITION: x, y */
#define GS_DRAWENV MAIN_VAR(0x80058BA0u)
#define GS_DISPENV MAIN_VAR(0x80058C00u)
#define GS_OFFSET MAIN_VAR(0x80058C18u) /* GsORGOFSX, Y: what the GTE adds */
#define GS_WIDTH MAIN_VAR(0x80058E10u)
#define GS_HEIGHT MAIN_VAR(0x80058E18u)
#define GS_IDENTITY3 MAIN_VAR(0x80058F48u) /* the start of the camera: pixels are not square */
#define GS_CLIP MAIN_VAR(0x80058F70u) /* x, y, w, h */
#define GS_CLEAR MAIN_VAR(0x80054C20u) /* the 2 packets that clear the pictures */
#define GS_WORK NEXT_PRIM /* GsOUT_PACKET_P: where the next packet goes */
#define GS_3D_A MAIN_VAR(0x8005AB24u)
#define GS_3D_B MAIN_VAR(0x80058F44u) /* set by GsInit3D */
#define VIDEO_MODE MAIN_VAR(0x8004F3B4u) /* libetc: 1 = PAL */
/* a matrix: 3x3 numbers, then the move */
enum { MAT_T = 20, MAT_SIZE = 32 };
/* GsCOORDINATE2 */
enum { CO_FLAG = 0, CO_LOCAL = 4, CO_WORLD = 36, CO_PARENT = 72, CO_CHILD = 76 };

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
    pc_ApplyMatrixLV(a, b + MAT_T, HOST(t));
    if (out == a)
        pc_MulMatrix(a, b);
    else
        pc_MulMatrix2(a, b);
    for (int i = 0; i < 3; i++)
        MEM_SW(out + MAT_T + 4 * i, t[i] + MEM_LW(a + MAT_T + 4 * i));
}

void pc_GsSetLsMatrix(u32 m)
{
    pc_SetRotMatrix(m);
    pc_SetTransMatrix(m);
}

void pc_GsInitCoordinate2(u32 parent, u32 co) /* parent, coordinate system */
{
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

void pc_GsGetLw(u32 co, u32 out) /* to the world */
{
    local_to_world(co, out);
}

void pc_GsGetLs(u32 co, u32 out) /* to the screen */
{
    local_to_world(co, out);
    mul_coord(GS_VIEW, out, out);
}

void pc_GsGetLws(u32 co, u32 world, u32 out) /* both */
{
    local_to_world(co, world);
    copy_matrix(out, world);
    mul_coord(GS_VIEW, out, out);
}

void pc_GsScaleScreen(u32 scale)
{
    static s32 size[3];
    for (int i = 0; i < 3; i++)
        size[i] = (s16)MEM_LH(scale + 2 * i);
    copy_matrix(GS_VIEW, GS_IDENTITY2);
    pc_ScaleMatrix(GS_VIEW, HOST(size));
    for (int i = 0; i < 3; i++)
        MEM_SW(GS_VIEW + MAT_T + 4 * i, (s32)(MEM_LW(GS_VIEW + MAT_T + 4 * i) * (u32)size[i]) / 4096);
}

/* ---- camera -------------------------------------------------------------- */
enum { VIEW_AT = 0, VIEW_TO = 12, VIEW_ROLL = 24, VIEW_PARENT = 28 }; /* GsRVIEW2 */

static s32 square_root(u32 v) { return (s32)pc_SquareRoot0(v); }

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
    pc_MulMatrix(GS_VIEW, HOST(m));
}

static void start_view(u32 view)
{
    s32 roll = -(s32)MEM_LW(view + VIEW_ROLL); /* in degrees * 4096 */
    s32 cosine = pc_rcos(roll / 360), sine = pc_rsin(roll / 360);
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
    pc_ApplyMatrixLV(GS_VIEW, HOST(at), GS_VIEW + MAT_T);
    if (MEM_LW(view + VIEW_PARENT)) { /* the camera is fixed to something */
        local_to_world(MEM_LW(view + VIEW_PARENT), HOST(parent));
        pc_TransposeMatrix(HOST(parent), HOST(back));
        pc_ApplyMatrixLV(HOST(back), HOST(parent) + MAT_T, HOST(at));
        for (int i = 0; i < 3; i++)
            back[MAT_T / 4 + i] = -(u32)at[i];
        mul_coord(GS_VIEW, HOST(back), HOST(back));
        copy_matrix(GS_VIEW, HOST(back));
    }
    copy_matrix(GS_IDENTITY2, GS_VIEW);
}

/* Both return 1 if the camera looks at the place where it is */
s32 pc_GsSetRefView2(u32 view)
{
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
        return 1;
    }
    flat = square_root((u32)d[0] * d[0] + (u32)d[2] * d[2]);
    turn('x', -divide(-d[1] * 4096, length), divide(flat << 12, length));
    if (flat)
        turn('y', -divide(d[0] * 4096, flat), divide(d[2] * 4096, flat));
    finish_view(view);
    return 0;
}

/* 4096 * d / the square root of sum (sum is at least d * d) */
static s32 part(u32 d, u32 sum)
{
    u32 square = d * d, zeros = pc_Lzc(square);
    if (zeros > 12)
        return divide((s32)(d << 12), square_root(sum));
    CPU t;
    rt_divu(&t, square << zeros, sum >> (12 - zeros));
    s32 root = pc_csqrt(t.lo);
    return (s32)d < 0 ? -root : root;
}

s32 pc_GsSetRefView2L(u32 view) /* more exact: no bits are dropped */
{
    u32 d[3], sum, flat, zeros;
    s32 cosine;
    start_view(view);
    for (int i = 0; i < 3; i++)
        d[i] = MEM_LW(view + VIEW_TO + 4 * i) - MEM_LW(view + VIEW_AT + 4 * i);
    flat = d[0] * d[0] + d[2] * d[2];
    sum = flat + d[1] * d[1];
    if (!sum) {
        return 1;
    }
    zeros = pc_Lzc(flat);
    if (zeros > 12) {
        s32 root = square_root(flat);
        cosine = divide(root << 12, square_root(sum));
    } else {
        CPU t;
        rt_divu(&t, flat << zeros, sum >> (12 - zeros));
        cosine = pc_csqrt(t.lo);
    }
    turn('x', -part(-d[1], sum), cosine);
    if (flat) {
        s32 sine = -part(d[0], flat);
        turn('y', sine, part(d[2], flat));
    }
    finish_view(view);
    return 0;
}

/* ---- lights -------------------------------------------------------------- */
void pc_GsSetLightMatrix(u32 m)
{
    static u32 light[MAT_SIZE / 4];
    copy_matrix(HOST(light), GS_LIGHT_WS);
    pc_PushMatrix();
    pc_MulMatrix(HOST(light), m);
    pc_PopMatrix();
    pc_SetLightMatrix(HOST(light));
}

s32 pc_GsSetFlatLight(u32 id, u32 light) /* number 0-2, light: direction x, y, z and colour r, g, b */
{
    u32 sum = 0;
    s32 length;
    for (int i = 0; i < 3; i++)
        sum += MEM_LW(light + 4 * i) * MEM_LW(light + 4 * i);
    length = (s32)pc_SquareRoot0(sum);
    if (!length) {
        return -1;
    }
    for (int i = 0; id < 3 && i < 3; i++) {
        CPU t;
        rt_div(&t, -MEM_LW(light + 4 * i) << 12, length);
        MEM_SH(GS_LIGHT_WS + 6 * id + 2 * i, t.lo);
        MEM_SH(GS_LIGHT_COLOR + 6 * i + 2 * id, ((s32)(MEM_LB(light + 12 + i) & 0xFF) << 12) / 255);
    }
    pc_SetColorMatrix(GS_LIGHT_COLOR);
    return 0;
}

void pc_GsSetLightMode(u32 mode)
{
    if (mode <= 3)
        MEM_SW(GS_LIGHT_MODE, mode);
    else
        printf("GsSetLightMode: no mode %d\n", (s32)mode);
}

void pc_GsSetFogParam(u32 fog)
{
    pc_SetDQA((s16)MEM_LH(fog));
    pc_SetDQB(MEM_LW(fog + 4));
    pc_SetFarColor(MEM_LB(fog + 8) & 0xFF, MEM_LB(fog + 9) & 0xFF, MEM_LB(fog + 10) & 0xFF);
}

void pc_GsSetAmbient(s32 r, s32 g, s32 b)
{
    pc_SetBackColor(r >> 4, g >> 4, b >> 4);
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
    pc_PutDrawEnv((DRAWENV *)(uintptr_t)GS_DRAWENV);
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
        pc_PutDrawEnv((DRAWENV *)(uintptr_t)GS_DRAWENV);
    } else {
        pc_SetGeomOffset(x, y);
        MEM_SH(GS_OFFSET, x);
        MEM_SH(GS_OFFSET + 2, y);
    }
}

static void buffer_changed(void)
{
    set_clip(MEM_LH(GS_CLIP), MEM_LH(GS_CLIP + 2), MEM_LH(GS_CLIP + 4), MEM_LH(GS_CLIP + 6));
    set_offset((s16)MEM_LH(GS_CENTER), (s16)MEM_LH(GS_CENTER + 2));
}

void pc_InitGeom(void) /* without its patch of the PS1's system */
{
    static const s32 start[7] = { 0, 0, 1000, -4194, 0x1400000, 341, 256 }; /* ofx ofy h dqa dqb zsf3 zsf4 */
    for (int i = 0; i < 7; i++)
        gte_write_ctrl((CPU *)0, 24 + i, (u32)start[i]);
}

/* width, height, mode (1 interlace, 4 the GPU adds the offset, bits 4-5 how to reset), dither, 24 bit */
void pc_GsInitGraph(u32 w, u32 h, u32 mode, u32 dither, u32 rgb24)
{
    w &= 0xFFFF;
    h &= 0xFFFF;
    pc_ResetGraph((mode >> 4 & 3) == 3 ? 3 : 0);

    for (int i = ENV_OFS; i < ENV_TPAGE; i += 2)
        MEM_SH(GS_DRAWENV + i, 0);
    MEM_SH(GS_DRAWENV + ENV_TPAGE, 0);
    MEM_SB(GS_DRAWENV + ENV_DTD, dither);
    MEM_SB(GS_DRAWENV + ENV_DFE, 0);
    MEM_SB(GS_DRAWENV + ENV_ISBG, 0);
    pc_PutDrawEnv((DRAWENV *)(uintptr_t)GS_DRAWENV);
    for (int i = 0; i < DISP_INTER; i += 2)
        MEM_SH(GS_DISPENV + i, i == 4 ? w : i == 6 ? h : 0);
    if (MEM_LW(VIDEO_MODE) == 1) {
        MEM_SH(GS_DISPENV + DISP_SCREEN + 2, 24);
        MEM_SB(GS_DISPENV + DISP_PAD, 1);
    }
    MEM_SB(GS_DISPENV + DISP_INTER, mode & 1);
    MEM_SB(GS_DISPENV + DISP_RGB24, rgb24);
    MEM_SH(GS_GPU_OFFSET, mode & 4);
    pc_PutDispEnv((DISPENV *)(uintptr_t)GS_DISPENV);

    pc_InitGeom();
    pc_SetFarColor(0, 0, 0);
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

void pc_GsInit3D(void)
{
    MEM_SH(GS_CENTER, (s32)MEM_LW(GS_WIDTH) / 2);
    MEM_SH(GS_CENTER + 2, (s32)MEM_LW(GS_HEIGHT) / 2);
    set_offset((s16)MEM_LH(GS_CENTER), (s16)MEM_LH(GS_CENTER + 2));
    MEM_SW(GS_3D_A, 10);
    MEM_SW(GS_LIGHT_MODE, 0);
    MEM_SW(GS_3D_B, 0x3FFF);
}

void pc_GsDefDispBuff(s32 x0, s32 y0, s32 x1, s32 y1) /* x, y of the first picture, x, y of the second */
{
    const u32 arg[] = { x0, y0, x1, y1 };
    for (int i = 0; i < 4; i++) {
        u32 at = 2 * (i >> 1) + 4 * (i & 1);
        MEM_SH(GS_BUFFER + at, arg[i]);
        MEM_SH(GS_BUFFER2 + at, MEM_LH(GS_GPU_OFFSET) & 0xFFFF ? 0 : arg[i]);
    }
    buffer_changed();
}

void pc_GsSwapDispBuff(void) /* show the finished picture, draw into the other */
{
    MEM_SH(GS_DISPENV, buffer_x(0));
    MEM_SH(GS_DISPENV + 2, buffer_y(0));
    pc_PutDispEnv((DISPENV *)(uintptr_t)GS_DISPENV);
    pc_SetDispMask(1);
    MEM_SW(GS_FRAME, MEM_LW(GS_FRAME) == 0xFFFFFFFFu ? 1 : MEM_LW(GS_FRAME) + 1); /* 0 = "changed" */
    MEM_SH(GS_ACTIVE, !(MEM_LH(GS_ACTIVE) & 0xFFFF));
    buffer_changed();
}

void pc_GsSetOffset(s32 x, s32 y) { set_offset(x, y); }

void pc_GsSetClip(u32 r)
{
    set_clip(MEM_LH(r), MEM_LH(r + 2), MEM_LH(r + 4), MEM_LH(r + 6));
}

void pc_GsSortClear(u32 r, u32 g, u32 b, u32 ot) /* r, g, b, ordering table */
{
    const u32 arg[] = { r, g, b, ot };
    u32 packet = GS_CLEAR + 16 * (s16)MEM_LH(GS_ACTIVE), tag = MEM_LW(ot + OT_TAG);
    s32 w = (s32)MEM_LW(GS_WIDTH);
    for (int i = 0; i < 3; i++)
        MEM_SB(packet + 4 + i, arg[i]);
    MEM_SH(packet + 8, buffer_x(0));
    MEM_SH(packet + 10, buffer_y(0));
    MEM_SH(packet + 12, MEM_LB(GS_DISPENV + DISP_RGB24) & 0xFF ? w * 3 / 2 : w);
    MEM_SH(packet + 14, MEM_LW(GS_HEIGHT));
    MEM_SW(packet, (MEM_LW(packet) & 0xFF000000u) | (MEM_LW(tag) & 0xFFFFFF));
    MEM_SW(tag, (MEM_LW(tag) & 0xFF000000u) | (packet & 0xFFFFFF));
}

/* ---- ordering table, frames ---------------------------------------------- */
void pc_GsClearOt(u32 offset, u32 point, u32 ot) /* table: length (2^n), entries, offset, point, end */
{
    u32 entries = MEM_LW(ot + OT_ORG), n = 1u << (MEM_LW(ot + OT_LENGTH) & 31);
    MEM_SW(ot + OT_OFFSET, offset & 0xFFFF);
    MEM_SW(ot + OT_POINT, point & 0xFFFF);
    store_ptr(ot + OT_TAG, entries + 4 * n - 4);
    pc_ClearOTagR(entries, n);
}

s32 pc_GsGetActiveBuff(void) { return (s16)MEM_LH(GS_ACTIVE); }

/* ---- models -------------------------------------------------------------- */
void pc_GsMapModelingData(u32 tmd) /* offsets in a TMD become addresses, once */
{
    u32 flags = MEM_LW(tmd), base = tmd + 8;
    if (flags & 1)
        return;
    MEM_SW(tmd, flags | 1);
    for (s32 i = 0, n = (s32)MEM_LW(tmd + 4); i < n; i++)
        for (int j = 0; j <= 16; j += 8)
            MEM_SW(base + 28 * i + j, MEM_LW(base + 28 * i + j) + base);
}

s32 pc_GsLinkObject3(u32 pmd, u32 object) /* PMD, object handlers; the result is the number of objects */
{
    u32 packets = pmd + (MEM_LW(pmd + 8) & ~3u), at = pmd + 16;
    s32 n = (s32)MEM_LW(pmd + 12);
    for (s32 i = 0; i < n; i++, object += 24) {
        s32 pointers = (s32)MEM_LW(at);
        MEM_SW(object + 8, pmd);
        MEM_SW(object + 16, packets);
        MEM_SW(object + 12, at);
        at += 4 + 4 * (pointers > 0 ? pointers : 0);
    }
    return n;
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
void pc_GsLinkObject4(u32 tmd, u32 handler, u32 number)
{
    u32 object = tmd + 28 * number, face = MEM_LW(object + 16), n = MEM_LW(object + 20);
    u32 group = face, count = 0, last = 0;
    MEM_SW(handler + 8, object);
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
/* For riders (port_sort_rider): where the faces of the body went in the ordering table, and what to do with the board's.
 * The PS1 sorts faces by their middle, so a boot could be drawn over the long board although it was behind it. */
enum { BOARD_PART = 3, BOARD_TOP = 905 }; /* of the 12 parts, the one with the board and the boots; the boots end above */
static struct {
    int what; /* 0 any model, 1 a part of the body, 2 the board's part: only the boots, 3: only the board */
    int under; /* the camera sees the underside of the board */
    u32 nearest, farthest; /* of the whole body, of the boots */
} rider;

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
        if (rider.what >= 2) {
            int board = 1;
            for (u32 i = 0; i < n; i++)
                board &= (s16)MEM_LH(at[i] + 2) >= BOARD_TOP;
            if (board != (rider.what == 3))
                continue;
        }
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
        u32 xy[4];
        u16 z[4];
        for (int i = 0; i < 3; i++) {
            xy[i] = gte_read_data((CPU *)0, 12 + i);
            z[i] = (u16)gte_read_data((CPU *)0, 17 + i);
            MEM_SW(packet + 8 + step[kind] * i, xy[i]);
        }
        if (n == 4) {
            gte_write_data((CPU *)0, 0, MEM_LW(at[3]));
            gte_write_data((CPU *)0, 1, MEM_LW(at[3] + 4));
            gte_command((CPU *)0, 0x0180001); /* RTPS */
            xy[3] = gte_read_data((CPU *)0, 14);
            z[3] = (u16)gte_read_data((CPU *)0, 19);
            MEM_SW(packet + 8 + step[kind] * 3, xy[3]);
        }
        if (rider.what) /* for the depth test in the modern picture */
            gpu_note_depth(packet, xy, z, (int)n);
        gte_command((CPU *)0, n == 4 ? 0x168002E : 0x158002D); /* average depth */
        place = (u32)((s32)gte_read_data((CPU *)0, 7) >> (shift & 31));
        if (rider.what == 3 && rider.nearest != ~0u) {
            if (rider.under) /* over everything else of him */
                place = rider.nearest > 1 && place >= rider.nearest ? rider.nearest - 1 : place;
            else if (place < rider.farthest) /* what is added last to a place is drawn first */
                place = rider.farthest;
        } else if (rider.what) {
            rider.nearest = place < rider.nearest ? place : rider.nearest;
            if (rider.what == 2)
                rider.farthest = place > rider.farthest ? place : rider.farthest;
        }
        place = ot + (place << 2);
        MEM_SW(packet, MEM_LW(place) | (size / 4 - 1) << 24);
        MEM_SW(place, packet & 0xFFFFFF);
    } while (--count > 0);
}

extern s32 port_redraw; /* between.c: the picture between two moments of a race is made, the other packets are free */

void pc_GsSortObject3(u32 object, u32 ot, u32 shift) /* object handler, ordering table, shift */
{
    u32 attributes = MEM_LW(object), list = MEM_LW(object + 12), n;
    if ((s32)attributes < 0) /* switched off */
        return;
    n = MEM_LW(list);
    for (u32 i = 1; i <= n; i++) {
        u32 group = MEM_LW(object + 8) + (MEM_LW(list + 4 * i) & ~3u);
        sort_faces(group, MEM_LW(object + 16), MEM_LW(ot + OT_ORG), shift, ((MEM_LH(GS_ACTIVE) & 0xFFFF) != 0) ^ (port_redraw != 0),
                   (MEM_LH(group + 2) & 0x20) || (attributes & 0x100));
    }
}

/* Is the camera below the board? Its place in the part's own space is where rotation * place + move = 0, but the
 * rotation may have other scales for x and y; three corners of the underside tell by their order, without rounding. */
static int under_board(void)
{
    static const float at[3][3] = {{-184, 977, 0}, {220, 977, 0}, {-184, 977, 300}};
    float r[9], p[3][3];
    for (int i = 0; i < 9; i++)
        r[i] = (float)(s16)(gte_read_ctrl((CPU *)0, i / 2) >> (i & 1) * 16) / 4096;
    for (int i = 0; i < 9; i++)
        p[i / 3][i % 3] = r[i % 3 * 3] * at[i / 3][0] + r[i % 3 * 3 + 1] * at[i / 3][1] + r[i % 3 * 3 + 2] * at[i / 3][2] +
                          (float)(s32)gte_read_ctrl((CPU *)0, 5 + i % 3);
    return p[0][0] * (p[1][1] * p[2][2] - p[1][2] * p[2][1]) - p[0][1] * (p[1][0] * p[2][2] - p[1][2] * p[2][0]) +
               p[0][2] * (p[1][0] * p[2][1] - p[1][1] * p[2][0]) > 0;
}

/* Draw part n of a rider; n = -1: now come his parts. The board's part is called again with n = -2 after all others,
 * with its matrix: then the board itself is drawn. */
void port_sort_rider(void *part, void *ot, s32 shift, s32 n)
{
    if (n == -1) {
        rider.nearest = ~0u;
        rider.farthest = 0;
        return;
    }
    rider.what = n == -2 ? 3 : n == BOARD_PART ? 2 : 1;
    rider.under = n == -2 && under_board();
    pc_GsSortObject3((u32)(uptr)part, (u32)(uptr)ot, (u32)shift);
    rider.what = 0;
}

void pc_GsSetProjection(s32 h) { pc_SetGeomScreen(h); }
void pc_GsDrawOt(u32 ot) { pc_DrawOTag(MEM_LW(ot + OT_TAG)); }
void pc_GsSetWorkBase(u32 packets) { store_ptr(GS_WORK, packets); }

/* ---- reading a model face by face ---------------------------------------- */
#define TMD_VERTS MAIN_VAR(0x80054C0Cu)
#define TMD_NORMS MAIN_VAR(0x80054C10u)
#define TMD_FACE MAIN_VAR(0x80054C14u)
#define TMD_COUNT MAIN_VAR(0x80054C18u)

s32 pc_OpenTMD(u32 tmd, u32 number) /* model, object number; the result is the number of faces */
{
    u32 base = tmd + 12, object = base + 28 * number;
    MEM_SW(TMD_VERTS, base + MEM_LW(object));
    MEM_SW(TMD_NORMS, base + MEM_LW(object + 8));
    MEM_SW(TMD_FACE, base + MEM_LW(object + 16));
    MEM_SW(TMD_COUNT, MEM_LW(object + 20));
    return MEM_LW(object + 20);
}

/* TMD_PRIM: header, colours, texture page, palette, texture places, corners, normals, numbers */
enum { TP_RGB = 4, TP_PAGE = 20, TP_CLUT = 22, TP_UV = 24, TP_V = 32, TP_N = 64, TP_VERTS = 96, TP_NORMS = 100,
       TP_VN = 104, TP_NN = 112, TP_SIZE = 120 };

u32 pc_ReadTMD(u32 p) /* the result is 0 for an unknown kind of face */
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
    u32 face = MEM_LW(TMD_FACE), verts = MEM_LW(TMD_VERTS), norms = MEM_LW(TMD_NORMS);
    int k = 0;
    for (int i = 0; i < TP_SIZE; i += 4)
        MEM_SW(p + i, 0);
    MEM_SW(p, MEM_LW(face));
    while (k < 16 && kinds[k].header != (MEM_LW(face) & 0xFDFFFFFFu))
        k++;
    if (k == 16) {
        printf("ReadTMD: unknown face %08x\n", MEM_LW(face));
        return 0;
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
    return p;
}
