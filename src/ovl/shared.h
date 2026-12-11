#ifndef OVL_SHARED_H
#define OVL_SHARED_H

/* Included by every overlay C file (src/ovl/<overlay>.c). Functions written
   once for several overlays are in src/ovl/shared/NAME.c; tools/use_shared.py
   puts `#include "ovl/shared/NAME.c"` in each overlay that has them. Their
   names (s_<overlay>_<address>, variables sd_...) are the same in every
   overlay (tools/align_shared.py). */

#include "common.h"
#include "psyq.h"
#include "game.h"

/* libgte types */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
extern MATRIX *RotMatrixX(long r, MATRIX *m);

/* Primitives copied whole into the packet buffer */
typedef struct {
    u32 w[3];
} ShPrim3;
typedef struct {
    u32 w[5];
} ShPrim5;

/* The next free primitive in the current packet buffer (main program) */
extern u32 *D_80058ACC;

/* 10 sets of up to 58 points (0xC bytes each), ended by unk0 < 0 */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} ShPoint;
typedef struct {
    ShPoint p[58];
} ShPointSet; /* 0x2B8 */
extern ShPointSet sd_comb_8009A910[10];

/* 8 coloured entries of 0x34 bytes */
typedef struct {
    u8 pad0[4];
    u8 r, g, b;
    u8 flags; /* bit 1: s_comb_8009624C */
    u8 pad8[0xC];
    ShPrim3 prim; /* 0x14 */
    s16 unk20;
    s16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} ShColor;
extern s32 sd_comb_800A5B30;
extern ShColor sd_comb_800A5B38[8];

/* heap blocks of the s_comb_80076EF8 group */
extern void *sd_comb_800A4D10;
extern void *sd_comb_800A4D14;
extern void *sd_comb_800A4D18;

/* The 0x3BF4-byte block of a rider saved and restored as a whole */
typedef struct {
    s32 w[0x3BF4 / 4];
} ShBlock3BF4;

/* A drawing widget (unk4: its data) */
typedef struct {
    s32 unk0;
    u8 *unk4;
} ShWidget;

/* Race settings block (pointer at sd_comb_800A5D5C) */
typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    s16 pad16;
    s32 unk18;
} ShRace;
extern ShRace *sd_comb_800A5D5C;

/* libgs / libgte functions overlays call */
extern void GsInitCoordinate2(void *super, void *base);
extern int GsSetRefView2(void *pv);
extern int ratan2(int y, int x);
extern long SquareRoot0(long a);
extern long SquareRoot12(long a);

#endif /* OVL_SHARED_H */
