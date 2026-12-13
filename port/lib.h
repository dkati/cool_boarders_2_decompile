/* PsyQ library functions of the PC port that other files of port/ call: they take ordinary
 * arguments (see native.txt). */
#pragma once
#include "runtime.h"

/* Structures of the game with pointers in them */
enum {
    PTR = sizeof(void *),
    /* GsOT, an ordering table: length (2^n), first entry, offset, point, last entry */
    OT_LENGTH = 0, OT_ORG = PTR, OT_OFFSET = 2 * PTR, OT_POINT = OT_OFFSET + 4, OT_TAG = OT_POINT + 4,
};
static inline void store_ptr(u32 at, u32 value) /* (4 bytes are enough to read one) */
{
    MEM_SW(at, value);
    if (PTR == 8)
        MEM_SW(at + 4, 0);
}

/* libgte.c */
void pc_SetRotMatrix(u32 m);
void pc_SetTransMatrix(u32 m);
void pc_SetLightMatrix(u32 m);
void pc_SetColorMatrix(u32 m);
void pc_PushMatrix(void);
void pc_PopMatrix(void);
u32 pc_MulMatrix(u32 a, u32 b);
u32 pc_MulMatrix2(u32 a, u32 b);
u32 pc_ApplyMatrixLV(u32 m, u32 v, u32 out);
u32 pc_ScaleMatrix(u32 m, u32 v);
u32 pc_SquareRoot0(s32 a);
void pc_SetGeomScreen(s32 h);
void pc_SetDQA(s32 a);
void pc_SetDQB(s32 b);
void pc_SetFarColor(s32 r, s32 g, s32 b);
void pc_SetBackColor(s32 r, s32 g, s32 b);
void pc_SetGeomOffset(s32 x, s32 y);
u32 pc_TransposeMatrix(u32 a, u32 b);
s32 pc_rsin(s32 a);
s32 pc_rcos(s32 a);
s32 pc_csqrt(s32 a);
s32 pc_Lzc(u32 v);

/* libgpu.c */
typedef struct { s16 x, y, w, h; } RECT;
typedef struct {
    RECT disp, screen;
    u8 isinter, isrgb24, pad0, pad1;
} DISPENV; /* 0x14 */
typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd, dfe, isbg, r0, g0, b0;
    u32 tag, code[15]; /* DR_ENV */
} DRAWENV; /* 0x5C */
void pc_DrawOTag(u32 ot);
u32 pc_ClearOTagR(u32 ot, s32 n);
s32 pc_ResetGraph(s32 mode);
DRAWENV *pc_PutDrawEnv(DRAWENV *e);
DISPENV *pc_PutDispEnv(DISPENV *e);
void pc_SetDispMask(s32 on);

