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
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern MATRIX D_80058E20; /* the identity matrix */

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
    u8 pad8[8];
    s16 unk10;
    s16 unk12;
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

/* An ordering table header (really a GsOT: unk4 is its first entry, so
   unk4 + 0xC is entry 3 and unk4 + 0x1FFC the last of 0x800) */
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
    s16 unk1C;
} ShRace;
extern ShRace *sd_comb_800A5D5C;

/* A GsOT (ordering table header), 0x14 bytes */
typedef struct {
    u32 length;
    u32 *org;
    u32 offset;
    u32 point;
    u32 *tag;
} ShGsOT;
/* Per player (1 here) and per display buffer */
extern ShGsOT sd_comb_800A49E4[1][2];
extern ShGsOT *sd_comb_800A5D0C[1];

/* A 16-byte TILE primitive */
typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} ShTile;

/* Two palette rows saved from VRAM (16 colours each), next to each other */
extern u32 sd_comb_800A5088[16];
extern u32 sd_comb_800A50C8[16];

/* Counters of the VRAM animations (s_comb_80080808, s_comb_80080FD8) */
typedef struct {
    s16 c0; /* s_comb_80080808 */
    s16 c1; /* s_comb_80080FD8 */
} ShAnimCount;
extern ShAnimCount sd_comb_8009C5C4;

/* Screen size (main program) */
extern s32 D_80058E10, D_80058E18;

/* VRAM animation settings (s_comb_800967EC, s_comb_8007E960) */
extern u16 sd_comb_8009FF58[16];
/* Status flags of the race (s_comb_80063DDC clears them) */
extern s32 sd_comb_800A5AE4;

/* The riders (2 slots; 1-player overlays use the first). Their structure is
   laid out differently in BP, so files cast it to their own type. */
extern u8 *sd_comb_800A5B10[2];

/* libgs / libgte functions overlays call */
extern void GsInitCoordinate2(void *super, void *base);
extern int GsSetRefView2(void *pv);
extern int ratan2(int y, int x);
extern long SquareRoot0(long a);
extern long SquareRoot12(long a);
extern int GsGetActiveBuff(void);
extern void ClearOTagR(u32 *ot, int n);
extern void ReadGeomOffset(long *ofx, long *ofy);
extern long ReadGeomScreen(void);
extern void InitClip(void *evbfad, long h, long v, long h2, long near, long far);
extern void GsLinkObject3(u32 pmd_base, void *objp);
extern void SetPolyGT4(void *p);
extern u16 GetTPage(int tp, int abr, int x, int y);
extern void GsSetFlatLight(int id, void *lt);
extern void GsSetAmbient(long r, long g, long b);
extern u16 GetClut(int x, int y);

#endif /* OVL_SHARED_H */
