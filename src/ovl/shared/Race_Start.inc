/* What differs between the overlays in the start of a race */
#ifdef OVL_COMB
#define RS_SET g_DebugSwitches
#define RS_B18 g_StartLightLane
#elif defined(OVL_VS)
#define RS_SET g_DebugSwitches
#define RS_B18 g_StartLightLane
#else
#define RS_SET g_DebugSwitches2
#define RS_B18 g_StartLightLane2
#endif
#if defined(OVL_HP) || defined(OVL_OMT)
#define RS_TMD g_FlyerModel2
#else
#define RS_TMD g_FlyerModel
#endif
#ifdef OVL_FREE
#define RS_LOADED g_FlyerReady2
#else
#define RS_LOADED g_FlyerReady
#endif
#if OVL_RIDER == 0
#define RS_START RunRecord_Start
#else
#define RS_START RunRecord_Start2
#endif
#if defined(OVL_HP) || defined(OVL_TM)
#define RS_CLEAR Race_ClearEvent
#else
#define RS_CLEAR Race_ClearSpare
#endif
#ifdef OVL_SBC2
#define RS_HUD 1
#else
#define RS_HUD 0
#endif
extern s16 g_GoofyRiders[];
extern SceneLight g_Lights[3];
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
extern s32 File_Load();
extern s32 Heap_Free(void *ptr);
extern char *g_DemoFile;             /* the file of the demo */
extern RunRecord *g_GhostRun;  /* the saved run to race against */
#endif
#ifdef OVL_TM
extern void Park_Start();
extern u32 *g_CoursePictures;
#endif
#include "ovl/shared/race_calls.inc"

#ifdef PORT
/* port/own_course.c: the tables of a course of the player's own */
void port_own_course_tables(s32 course, s32 *start_x, s32 *start_z, u8 *spots, u8 *times, s32 *progress, s16 *talks,
                            s32 *cameras);
#endif

/* Everything that starts afresh with a race: state = see Race_Run,
   demo = nobody plays, half = one-lane course. */
static void Race_StartCommon(ShRace *race, s32 state, s32 demo, s32 half) {
    s32 snow = g_GoofyRiders[race->rider] != 0 ? -1 : 0;
    s16 mode = race->course;
    s32 a, b, i, play = -1;

#ifdef PORT
    port_own_course_tables(mode, &g_StartX.v[0][0], &g_StartZ.v[0][0], (u8 *)g_AllRespawnSpots,
                           (u8 *)g_AllSectionTimes, &g_ProgressLengths[0].len,
#if defined(OVL_SBC2)
                           g_CourseTalks2, NULL); /* no replay cameras */
#elif defined(OVL_SBC1)
                           g_CourseTalks, NULL);
#else
                           g_CourseTalks, &g_TrackCameras[0].count);
#endif
#endif
#ifdef OVL_TM
    a = 0;
#else
    a = demo != 0 || RS_SET[0] != 0 ? -1 : 0;
#endif
    b = RS_SET[1] != 0 ? -1 : 0;
    Race_ClearFlags();
    Lights_Set(mode);
    Anim_SetLights((LightWords *)&g_Lights[0], (LightWords *)&g_Lights[1],
                    (LightWords *)&g_Lights[2]);
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
        for (i = 0; i < RIDERS; i++) {
            Rider *r = g_Riders[i];

            #ifdef OVL_FREE
            if (i != 0) {
                RS_START(r, (u8 *)race + i * 10, g_GhostRun);
                continue;
            }
#endif
            RS_START(r, (u8 *)race + i * 10, 0);
            memcpy(&r->record, i == 0 ? "USER" : "CPU ", 4);
        }
        /* fallthrough */
    case 6:
        play = 0;
        break;
    }
#ifdef OVL_FREE
    /* watching: the first rider shows the recorded run */
    if (state == 7) {
        g_Riders[0]->record =
            g_Riders[1]->record;
        play = 0;
    } else if (state == 8) {
        RunRecord *run;

        File_Load(g_DemoFile, &run, 0);
        g_Riders[0]->record = *run;
        Heap_Free(run);
        play = 0;
    }
#endif
    Walls_Init();
    Race_SetUp(mode, (s16)snow, (s16)a, (s16)half, play);
    RS_CLEAR(demo);
    Shadow_Init(b);
    TextMenu_Reset();
    RespawnSpots_Select(mode);
    RacePads_Clear();
#ifdef OVL_TM
    Park_Start(g_CoursePictures);
#endif
    RS_B18 = RS_HUD;
    StartLights_ShowReady(RS_HUD);
    if (mode >= 3 && mode < 5 && RS_TMD != NULL) {
        Flyer_SetUp(RS_TMD, mode, (s16)RS_LOADED, (s16)g_Mirrored);
        RS_LOADED = 1;
    }
    Waterfall_SetUp(g_Mirrored);
}
#undef RS_SET
#undef RS_B18
#undef RS_TMD
#undef RS_LOADED
#undef RS_START
#undef RS_CLEAR
#undef RS_HUD
