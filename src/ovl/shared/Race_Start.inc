/* What differs between the overlays in the start of a race */
#ifdef OVL_COMB
#define RS_SET sd_comb_800A5D50
#define RS_B18 sd_comb_800A5B18
#elif defined(OVL_VS)
#define RS_SET sd_comb_800A5D50
#define RS_B18 sd_comb_800A5B18
#else
#define RS_SET sd_bp_8009FC88
#define RS_B18 sd_omt_8009BD3C
#endif
#if defined(OVL_HP) || defined(OVL_OMT)
#define RS_TMD sd_hp_8009A860
#else
#define RS_TMD sd_comb_800A4B20
#endif
#ifdef OVL_FREE
#define RS_LOADED D_80098374
#else
#define RS_LOADED sd_comb_8009A490
#endif
#if OVL_RIDER == 0
#define RS_START RunRecord_Start
#else
#define RS_START RunRecord_Start2
#endif
#if defined(OVL_HP) || defined(OVL_TM)
#define RS_CLEAR s_comb_8007891C
#else
#define RS_CLEAR s_comb_80065BA0
#endif
#ifdef OVL_SBC2
#define RS_HUD 1
#else
#define RS_HUD 0
#endif
extern s16 D_80010CE4[];
extern S80063E24_L sd_comb_800A5CD8[3];
extern s32 g_Mirrored;
extern s16 *RS_SET; /* the two switches of Race_Start */
extern s16 RS_B18;
extern u8 *RS_TMD; /* the flying object of courses 3 and 4 */
extern s32 RS_LOADED; /* its model has been flipped already */
extern void RS_START();
extern void RS_CLEAR();
extern void Speech_Clear(void);
extern void SoundQueue_Clear(void);
extern void Race_SetUp(s32 mode, s32 back, s16 halfpipe, s32 snow, s32 play);
extern void Walls_Init(void);
#ifdef OVL_FREE
extern s32 func_8001E968();
extern s32 Heap_Free(void *ptr);
extern s32 sd_bp_8009EA3C;             /* the file of the demo */
extern ShBlock3BF4 *g_GhostRun;  /* the saved run to race against */
#endif
#ifdef OVL_TM
extern void func_800740E4();
extern s32 sd_comb_800A5D2C;
#endif
#include "ovl/shared/race_calls.inc"

/* Everything that starts afresh with a race: state = see Race_Run,
   demo = nobody plays, half = one-lane course. */
static void Race_StartCommon(ShRace *race, s32 state, s32 demo, s32 half) {
    s32 snow = D_80010CE4[race->rider] != 0 ? -1 : 0;
    s16 mode = race->course;
    s32 a, b, i, play = -1;

#ifdef OVL_TM
    a = 0;
#else
    a = demo != 0 || RS_SET[0] != 0 ? -1 : 0;
#endif
    b = RS_SET[1] != 0 ? -1 : 0;
    Race_ClearFlags();
    s_comb_80063E24(mode);
    Anim_SetPlace((S80097074 *)&sd_comb_800A5CD8[0], (S80097074 *)&sd_comb_800A5CD8[1],
                    (S80097074 *)&sd_comb_800A5CD8[2]);
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
        for (i = 0; i < RIDERS; i++) {
            u8 *r = (u8 *)g_Riders[i];

            #ifdef OVL_FREE
            if (i != 0) {
                RS_START(r, (u8 *)race + i * 10, g_GhostRun);
                continue;
            }
#endif
            RS_START(r, (u8 *)race + i * 10, 0);
            memcpy(r + RIDER_RECORD, i == 0 ? "USER" : "CPU ", 4);
        }
        /* fallthrough */
    case 6:
        play = 0;
        break;
    }
#ifdef OVL_FREE
    /* watching: the first rider shows the recorded run */
    if (state == 7) {
        *(ShBlock3BF4 *)((u8 *)g_Riders[0] + RIDER_RECORD) =
            *(ShBlock3BF4 *)((u8 *)g_Riders[1] + RIDER_RECORD);
        play = 0;
    } else if (state == 8) {
        ShBlock3BF4 *run;

        func_8001E968(sd_bp_8009EA3C, &run, 0);
        *(ShBlock3BF4 *)((u8 *)g_Riders[0] + RIDER_RECORD) = *run;
        Heap_Free(run);
        play = 0;
    }
#endif
    Walls_Init();
    Race_SetUp(mode, (s16)snow, (s16)a, (s16)half, play);
    RS_CLEAR(demo);
    Shadow_Init(b);
    s_comb_80074230();
    RespawnSpots_Select(mode);
    RacePads_Clear();
#ifdef OVL_TM
    func_800740E4(sd_comb_800A5D2C);
#endif
    RS_B18 = RS_HUD;
    s_comb_80080938(RS_HUD);
    if (mode >= 3 && mode < 5 && RS_TMD != NULL) {
        s_comb_80080AB0(RS_TMD, mode, (s16)RS_LOADED, (s16)g_Mirrored);
        RS_LOADED = 1;
    }
    s_comb_8007FAB8(g_Mirrored);
}
#undef RS_SET
#undef RS_B18
#undef RS_TMD
#undef RS_LOADED
#undef RS_START
#undef RS_CLEAR
#undef RS_HUD
