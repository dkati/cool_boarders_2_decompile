/* for: bp comb free hp omt sbc1 sbc2 tm */
#if OVL_RIDER == 0
#define RL_LOAD Course_Load
#define RL_TMD g_PieceModels
#define RL_HEAD g_CourseHead
#else
#define RL_LOAD Course_Load2
#define RL_TMD g_PieceModels2
#define RL_HEAD g_CourseHead2
#endif
#ifdef OVL_COMB
#define RL_SET g_DebugSwitches
#define RL_FLAG g_HardMode
#else
#define RL_SET g_DebugSwitches2
#define RL_FLAG g_HardMode2
#endif
#if defined(OVL_COMB) || defined(OVL_SBC2)
#define RL_START Race_Start
#else
#define RL_START Race_Start2
#endif
#if RIDERS > 1
#define RL_FREE Race_Free
#else
#define RL_FREE Race_Free2
#endif
#if defined(OVL_SBC2) || defined(OVL_TM)
#define RL_MUSIC RaceSound_LoadForCourse
#else
#define RL_MUSIC RaceSound_Load
#endif
extern s32 D_80047D58;
extern s32 RL_FLAG;
extern s32 g_DemoFile;
extern s16 *RL_SET;
extern s32 RL_TMD, RL_HEAD;
extern s32 g_NearestWanted;
extern s32 g_CoursePieces;
extern s32 g_Mirrored;
extern s32 RL_LOAD(u8 *f, s16 *pl);
extern s32 Race_Alloc(void);
extern s32 Hud_AllocPictures(void);
extern void RL_START();
extern void RL_FREE(void);
#ifdef OVL_TM
/* The 13 sets of moving parts of the course */
typedef struct {
    s32 parts, head, tmd;
    s32 unkC, unk10;
    u8 models[0x200];
    u8 coords[0x280];
    s32 corner[8][3]; /* first point of the first 8 triangles */
} ParkCourse; /* 0x4F4 */
extern ParkCourse g_ParkCourses[13];
extern void *g_ParkWalls;
extern void *g_CourseObjects;
extern void *g_CourseCoords;
extern void Walls_Set();
#elif defined(OVL_FREE)
extern void Course_FreePartsAndCopies(void);
#else
extern void Course_FreeParts(void);
#endif
#ifdef OVL_FREE
extern u8 *sd_comb_800A5B1C;
extern ShBlock3BF4 *g_GhostRun;
extern void Figure_InitRider();
#endif
#ifdef OVL_COMB
extern s32 g_LinkState;
#endif
extern void Hud_FreePictures(void);
extern void Course_SetUpParts();
extern void Hud_SetPictures();
extern s32 Race_Loop();
extern void RL_MUSIC();
extern void Camera_SetView();
#include "ovl/shared/race_calls.inc"

#ifdef NON_MATCHING
/* Run one course. n: 0 = the player races, < 0 = demo number -n, 2 = ending
   pictures, other > 0 = a replay. Returns what to do next (0..5).
   state: 2..5 = the player races, 6 and 7 = watch the race again, 8 = demo,
   9 = ending pictures; 1 and 10..13 = leave. */
s32 Race_Run(u8 *f, s32 n) {
    s32 state = 0, time = 440, ok, first, half, i;
    u16 saved;
    u8 *r;

    SetDispMask(1);
    if (n < 0) {
        g_DemoFile = (&D_80047D58)[-n];
    }
#ifndef OVL_FREE
    RL_SET[0] = 0;
    RL_SET[1] = 0;
#endif
    RL_FLAG = ((s16 *)g_Race)[0x12] != 0;
    g_Mirrored = ((s16 *)g_Race)[0x13] != 0 ? -1 : 0;
#ifdef OVL_FREE
    if (n == 1) {
        /* the recorded run says whether the course is mirrored */
        g_Mirrored = ((u8 *)g_GhostRun)[8] != 0 ? -1 : 0;
    }
    RL_SET[0] = *(s16 *)(sd_comb_800A5B1C + 6);
    RL_SET[1] = *(s16 *)(sd_comb_800A5B1C + 4);
#endif
    ok = RL_LOAD(f, (s16 *)g_Race);
    ok &= Race_Alloc();
    ok &= Hud_AllocPictures();
    ok &= Hud_AllocDigits();
    StartLights_Save();
    RL_MUSIC();
    Hud_SetPictures();
    Hud_SetFonts();
#ifdef OVL_FREE
    for (i = 0; i < RIDERS; i++) {
        Figure_InitRider(g_Riders[i], i, -(((s16 *)g_Race)[i * 5] == 6));
    }
#endif
    if ((s16)ok != 0) {
#ifdef OVL_TM
        for (i = 0; i < 13; i++) {
            g_CourseCoords = g_ParkCourses[i].coords;
            g_CourseObjects = g_ParkCourses[i].models;
            Course_SetUpParts(g_ParkCourses[i].tmd, g_ParkCourses[i].parts, *(u16 *)(g_ParkCourses[i].head + 4));
        }
        Walls_Set(RL_TMD, g_ParkWalls);
#else
        Course_SetUpParts(RL_TMD, g_CoursePieces, *(u16 *)(RL_HEAD + 4));
#endif
        state = n == 0 ? 4 : n < 0 ? 8 : n == 2 ? 9 : 7;
    }
    first = state;
    while (state >= 2 && state < 10) {
        ShRace *race = g_Race;

        half = race->course == 1 || race->course == 6 || race->course == 0xF ? -1 : 0;
        RL_START(race, state, 0, half);
        NearModel_SetClip(g_NearestWanted, 400);
        Snowfall_Create(300);
        if (state < 6) {
            state = Race_Loop(2, 0);
        }
        if (state >= 6 && state < 10) {
            /* nobody plays */
            if (state == 9) {
                half = -1;
            }
            RL_START(g_Race, state, -1, half);
            r = (u8 *)g_Riders[0];
            saved = g_Race->pad16;
            if (state == 8) {
                time = 1800;
                Camera_SetView(r, (rand() & 1) == 0 ? 5 : 0);
            } else {
                time = *(s16 *)(r + RIDER_RECORD_END);
                if (state != 9) {
                    g_Race->pad16 = 0x10;
                }
            }
            for (i = 0; i < RIDERS; i++) {
                *(s32 *)((u8 *)g_Riders[i] + RIDER_TIME) = 0;
            }
            r[RIDER_WHO] = -1;
            state = Race_Loop(state, time);
            if (first == 7) {
                state = 1;
            } else if (first == 8 || first == 9) {
                /* seen to the end? */
                state = *(s32 *)((u8 *)g_Riders[0] + RIDER_TIME) < time ? 13 : 0;
            }
            g_Race->pad16 = saved;
        }
        Snowfall_Free();
#ifdef OVL_COMB
        if (g_LinkState == -1) {
            state = 0;
        }
#endif
    }
    VSync(0);
    SpuSetKey(0, 0x7F80FF);
    RL_FREE();
#if defined(OVL_FREE)
    Course_FreePartsAndCopies();
#elif !defined(OVL_TM)
    Course_FreeParts();
#endif
    Hud_FreeDigits();
    Hud_FreePictures();
    switch (state) {
    case 1:
        return 2;
    case 10:
        return 3;
    case 11:
        return 4;
    case 12:
        return 5;
    case 13:
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_Run);
#endif
#undef RL_LOAD
#undef RL_TMD
#undef RL_HEAD
#undef RL_SET
#undef RL_FLAG
#undef RL_START
#undef RL_FREE
#undef RL_MUSIC
