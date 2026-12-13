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

/* ---- the setup and records block at g_SetupBlock (saved on the memory card) ---- */

/* The 5 selections (rider, ...) kept in the game setup */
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

/* Game setup block at g_SetupBlock (the symbols g_SetupBlock.. are its fields) */
typedef struct {
    Sel5 sel[2];      /* 0x000 rider, board type (4 * style + type), jacket, trousers, board:
                         current [0] and saved [1]; with two players one for each */
    s16 course;       /* 0x014 0-9 races, 10-13 big air, 14 half pipe, 15 board park */
    s16 music;
    s32 mode;         /* 0x018 0 competition, 2 free style, 3 two players, 4 link cable, 5 big air,
                         6 big air contest, 7 half pipe, 8 board park */
    s16 rules;        /* 0x01C boost, time, trick, total */
    s16 handicap;
    s16 ghost;        /* 0x020 race against the ghost */
    s16 extraClothes; /* the code for them has been given */
    s16 hardMode;     /* 0x024 */
    s16 mirrorMode;
    s16 noRecords;    /* square four times on free style: no records */
    s16 stages;       /* 0x02A of the competition: 9, in hard mode 10 */
    u8 playerName[4]; /* 0x02C saved from here on (SaveBody.progress) */
    s16 unk30, unk32;
    s16 coursesOpen;  /* 0x034 how many, */
    s16 mirrorCoursesOpen; /* and in mirror mode */
    s16 ridersOpen;   /* 0x038 one bit each */
    s16 signBoards;   /* boards with a sign that have been won, one bit each style */
    s16 mirrorWon;    /* 0x03C the modes that may be chosen */
    s16 hardWon;
    s16 ownTimes;     /* 0x040 courses whose record is the player's, one bit each */
    s16 ownTricks;
    s16 ownTotals;
    s16 unk46, unk48;
    s16 ownBoardStyle; /* 0x04A the board from the board editor, -1 = none */
    s16 ownBoardType;
    s16 pad4E;
    s32 stage;        /* 0x050 of the competition */
    s32 unk54;
    s32 place;        /* 0x058 in the competition, 0 = first */
    RiderRec rec[8];               /* 0x05C D_80057124 */
    CourseRecords courseRec[10];  /* 0x59C g_CourseRecords */
    EventRecords eventRec[3];     /* 0xD1C g_BigAirRecords */
    Record pipeRec[3];             /* 0xE54 g_HalfPipeRecords */
    s32 unkE78;                    /* 0xE78 D_80057F40 */
    char name[0x22];               /* 0xE7C */
    char name2[0x22];              /* 0xE9E */
    SetupUnk16 unkEC0[3];               /* 0xEC0 g_ParkRecords */
    u8 padEF0[0x24];
    s32 unkF14;                    /* 0xF14 D_80057FDC */
    S32x4 unkF18[2];
    s32 unkF38;                    /* 0xF38 D_80058000 */
    S32x4 unkF3C[2];
} GameSetup; /* 0xF5C */
extern GameSetup g_SetupBlock;
#define g_Setup (&g_SetupBlock)

/* The start of a recorded run, also in memory (a ghost or a replay) */
typedef struct {
    s32 active;      /* 0 = nothing has been recorded */
    s32 unk4;
    s8 mirror;
    u8 course;
    s16 rider;
    s16 boardType;   /* 4 * style + type */
    s16 unkE;
} GhostInfo;

extern void File_InitTable(char **names, s32 count);
extern s32 Save_Load(void);
extern s32 State_GoMainMenu(GameState *state, s16 arg1);
extern s32 Image_LoadFile(char *name);  /* load a file into VRAM */
extern void *Heap_Alloc(u32 size);  /* heap alloc */
extern s32 Heap_Free(void *ptr);   /* heap free */

#endif /* GAME_H */
