#ifndef GAME_H
#define GAME_H

/* Types and functions of the main program that the overlays use too */

#include "common.h"

/* Shared state passed from main() to every overlay entry */
typedef struct {
    s32 mode;    /* overlay/mode to run next (see docs/overlays.md) */
    s32 unk4;
    s32 unk8;    /* -1 on the first boot (INIT shows the warning, sets up files) */
    s32 unkC[13];
} GameState;

/* ---- the setup and records block at D_800570C8 (saved on the memory card) ---- */

/* The 5 selections (course, ...) kept in the game setup */
typedef struct {
    s16 v[5];
} Sel5;

/* Per-rider record (0xA8 bytes, 8 of them at D_80057124) */
typedef struct {
    s16 unk0;
    s16 unk2[2];
    char name[2][2][0x22]; /* 0x06 */
    s16 unk8E;
    s32 unk90;
    s16 unk94[10]; /* per stage: result index, -1 = none */
} RiderRec;

/* One best score or time: value, 4 name letters, 2 bytes */
typedef struct {
    s32 value;
    u8 name[4];
    u8 unk8;
    u8 unk9;
    u8 padA[2];
} Record;

/* Records of one course (0xC0 bytes) */
typedef struct {
    s32 unk0[3];
    Record table[3][3];  /* 0x0C: three lists of the 3 best */
    s32 unk78;
    char name[0x22];     /* 0x7C */
    char name2[0x22];    /* 0x9E */
} CourseRecords;

/* Records of one event (0x68 bytes) */
typedef struct {
    Record best[3];
    char name[0x22];     /* 0x24 */
    char name2[0x22];    /* 0x46 */
} EventRecords;

typedef struct {
    u8 unk0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s32 unkC;
} SetupUnk16;

typedef struct {
    s32 v[4];
} S32x4;

/* Game setup block at D_800570C8 (the symbols D_800570C8.. are its fields) */
typedef struct {
    Sel5 sel[2];  /* 0x000 D_800570C8: current [0] and saved [1] */
    s16 unk14;    /* 0x014 D_800570DC: course */
    s16 unk16;
    s32 mode;     /* 0x018 D_800570E0 */
    s16 unk1C, unk1E, unk20, unk22, unk24, unk26, unk28, unk2A;
    u8 unk2C, unk2D, unk2E, unk2F;
    s16 unk30, unk32, unk34, unk36, unk38, unk3A, unk3C, unk3E;
    s16 unk40, unk42, unk44, unk46, unk48, unk4A, unk4C, pad4E;
    s32 stage;    /* 0x050 D_80057118 */
    s32 unk54;
    s32 unk58;
    RiderRec rec[8];               /* 0x05C D_80057124 */
    CourseRecords course[10];      /* 0x59C D_80057664 */
    EventRecords event[3];         /* 0xD1C D_80057DE4 */
    Record best[3];                /* 0xE54 D_80057F1C */
    s32 unkE78;                    /* 0xE78 D_80057F40 */
    char name[0x22];               /* 0xE7C */
    char name2[0x22];              /* 0xE9E */
    SetupUnk16 unkEC0[3];               /* 0xEC0 D_80057F88 */
    u8 padEF0[0x24];
    s32 unkF14;                    /* 0xF14 D_80057FDC */
    S32x4 unkF18[2];
    s32 unkF38;                    /* 0xF38 D_80058000 */
    S32x4 unkF3C[2];
} GameSetup; /* 0xF5C */
extern GameSetup D_800570C8;
#define g_Setup (&D_800570C8)

extern void File_InitTable(char **names, s32 count);
extern s32 func_80018F44(void);
extern s32 func_8001C130(GameState *state, s16 arg1);
extern s32 func_8001EB28(char *name);  /* load a file into VRAM */
extern void *func_8001F1A0(u32 size);  /* heap alloc */
extern s32 func_8001F378(void *ptr);   /* heap free */

#endif /* GAME_H */
