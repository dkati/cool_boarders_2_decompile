/* libgs for the PC: PsyQ's library for models, cameras and lights, part by part. The library's
 * variables stay where the PS1 program has them, because the game reads some of them itself.
 * Listed in overrides.txt; tools/port/gtetest.sh compares most of them with the original code. */
#include "runtime.h"
#include <stdio.h>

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
};
/* a matrix: 3x3 numbers, then the move */
enum { MAT_T = 20, MAT_SIZE = 32 };
/* GsCOORDINATE2 */
enum { CO_FLAG = 0, CO_LOCAL = 4, CO_WORLD = 36, CO_PARENT = 72, CO_CHILD = 76 };

/* libgte.c */
#define LIB(name) void ovr_##name(CPU *c)
LIB(SetRotMatrix); LIB(SetTransMatrix); LIB(SetLightMatrix); LIB(SetColorMatrix); LIB(PushMatrix);
LIB(PopMatrix); LIB(MulMatrix); LIB(MulMatrix2); LIB(ApplyMatrixLV); LIB(ScaleMatrix); LIB(SquareRoot0);
LIB(SetDQA); LIB(SetDQB); LIB(SetFarColor); LIB(SetBackColor);
LIB(ClearOTagR); /* libgpu.c */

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
