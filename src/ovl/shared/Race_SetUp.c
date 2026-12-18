/* for: bp comb free hp omt sbc1 tm vs */
#if defined(OVL_COMB) || defined(OVL_VS)
#define RS_MATCH /* two players */
#endif
#if OVL_RIDER == 0
#define RS_CAMS g_Cameras
#define RS_RECS 4
#define RS_FFB0 0
#define RS_SIZE g_RiderSizes
extern void *g_DrawTableMemory[VIEWS][2];
extern void *g_Cameras[RIDERS];
#define RS_BUFS g_DrawTableMemory
extern s16 g_GoofyRiders[];
extern void Rider_Init(Rider *r, Camera *cam, s32 back, s16 a3, s32 side, s32 b5);
extern void Rider_Restart(Rider *r, RiderStart *rec, s32 reset, s32 from);
#else
#define RS_CAMS g_Cameras2
#define RS_RECS 1
#ifdef OVL_HP
#define RS_FFB0 0
#else
#define RS_FFB0 -1
#endif
#define RS_SIZE g_RiderSizes2
#define RS_BUFS g_DrawTableMemory2
extern void *g_DrawTableMemory2[1][2];
extern void *g_Cameras2[1];
extern void Rider_Init2(Rider *r, Camera *cam, s32 back, s16 a3, s32 side, s32 b5);
extern void Rider_Restart2(Rider *r, RiderStart *rec, s32 reset, s32 from);
#endif
#ifdef OVL_VS
extern void *g_ScreenTableMemory, *g_ScreenTableMemoryB;
#endif
#ifdef RS_MATCH
extern void Rider_FillStart();
extern s32 g_LinkState;
extern s32 g_ScoreKind, g_CatchUpSpeed, g_LastCheckpoint;
#else
extern void Rider_FillStart2();
#endif
#ifdef OVL_SBC1
extern ShContest *g_Contest;
extern s16 g_OtherBoards[];
#define RS_LAP4 g_LastLapTime2
#else
extern s32 RS_SIZE[];    /* model scale per rider */
#define RS_LAP4 g_LastLapTime
#endif
#if defined(RS_MATCH)
extern s32 g_CatchUpRider;  /* two players: the one behind (-1, -2) is made faster, 0 none */
#elif defined(OVL_BP)
extern s32 g_TrickPanelOn;
#endif
extern RiderStart g_RiderStarts[];
extern Rider *g_Riders[RIDERS]; /* the riders */
extern s32 RS_LAP4;             /* the last of 5 lap times */
extern s16 g_CourseTalks[];  /* 10 lines of 3 per course */
extern s32 g_UnusedTalk;
extern u8 g_ContinueText[], g_RetireText[], g_RestartText[], g_SelectText[];
extern s32 g_RaceEnd;
extern s32 g_RaceClock;
extern s32 g_DepthShift;
extern s32 g_ScratchUsed;
extern s16 *g_CourseTalk;    /* the announcer's lines of this course */
extern u8 g_ScreenDarkness;
extern ShTile g_FadeTile;  /* the two halves of fading the screen */
extern ShTile g_LateFadeTile;
extern ShPrim3 g_FadeMode;
extern ShPrim3 g_LateFadeMode;
extern u8 g_EndDarkness;
extern u8 *g_PauseLines[6];
extern s16 g_ShowTrickNames;      /* pressed: the names of the tricks show */
#ifdef PORT
s32 port_trick_names(void); /* port/settings.c */
#endif
extern s32 g_SnowFalls;      /* draw the snow particles */
extern s32 g_PiecesAhead;     /* how many pieces ahead are drawn */
s32 port_pieces_ahead(s32 ps1); /* port/vars.c */
extern u8 g_NearScale[], g_FarScale[]; /* screen scales near / far */
extern void *g_Camera;   /* the camera in use */
extern s32 g_ScreenWidth, g_ScreenHeight;
extern u16 GetTPage(int tp, int abr, int x, int y);
extern u32 TimeLimit_Change(u32 n, s32 mode);
extern void Race_SetFrameRate(s32 arg0);
extern void Screen_SetLayout(s32 split);
extern void DrawTable_Init();
/* a black tile over the whole screen, half see-through */
#define FADE(p)                    \
    ((u8 *)&(p)->tag)[3] = 3;      \
    (p)->code = 0x62;              \
    (p)->r = (p)->g = (p)->b = 0;  \
    (p)->x = -g_ScreenWidth / 2;      \
    (p)->y = -g_ScreenHeight / 2;      \
    (p)->w = g_ScreenWidth;           \
    (p)->h = g_ScreenHeight;

#ifdef PORT
s32 port_guest_board(void); /* port/rival_guests.h */
#endif

#ifdef NON_MATCHING
/* Set up a race on course `mode`: drawing tables, the records the riders
   are drawn from (rec), their cameras, the announcer's lines, the fade and
   the sizes. back: rider 1 faces backwards; play: 1 = not a demo. */
void Race_SetUp(s32 mode, s32 back, s16 trickNames, s32 snow, s32 play) {
    s32 i;
    s16 *talk;
#if defined(OVL_SBC1)
    s32 me = g_Race->rider;
#endif

    g_RaceEnd = 0;
    TimeLimit_Change(0, 0);
    g_RaceClock = RS_FFB0;
    Race_SetFrameRate(2);
    g_ScratchUsed = 0;
    for (i = 0; i < VIEWS; i++) {
        DrawTable_Init(&g_DrawTables[i][0], RS_BUFS[i][0], 0xB);
        DrawTable_Init(&g_DrawTables[i][1], RS_BUFS[i][1], 0xB);
    }
#ifdef OVL_VS
    g_SplitKind = 1;
    Screen_SetLayout(1);
    DrawTable_Init(&g_ScreenTables[0], g_ScreenTableMemory, 4);
    DrawTable_Init(&g_ScreenTables[1], g_ScreenTableMemoryB, 4);
#else
    Screen_SetLayout(0);
#endif
#ifdef OVL_SBC1
    for (i = 0; i < 8; i++) {
        g_Contest->e[i].board = i == me ? g_Race->board : g_OtherBoards[i];
#ifdef PORT /* Gray and Snowman have their own boards (port/rival_guests.h) */
        if (i == me && port_guest_board() >= 0) {
            g_Contest->e[i].board = port_guest_board();
        }
#endif
    }
#endif
    for (i = 0; i < RS_RECS; i++) {
        s16 *pl = (s16 *)g_Race + (i != 0 && i != 2 ? 5 : 0);
        RiderStart *rec = &g_RiderStarts[i];

#if defined(OVL_COMB)
        Rider_FillStart(rec, i, i >= 2 ? ~pl[0] : pl[0], pl[1], -1, rec->parts, rec->coords, rec->params);
#elif defined(OVL_VS)
        {
            /* records 2 and 3 are the same riders as seen by the other one; they share the coordinates */
            RiderStart *of = &g_RiderStarts[i % 2];

            Rider_FillStart(rec, i, i >= 2 ? ~pl[0] : pl[0], pl[1], -1, rec->parts, of->coords, of->params);
        }
#elif defined(OVL_TM)
        Rider_FillStart2(rec, i, i != 0 ? ~pl[0] : pl[0], pl[1], 0xB4, rec->parts, rec->coords, rec->params);
#else
        Rider_FillStart2(rec, i, i != 0 ? ~pl[0] : pl[0], pl[1], -1, rec->parts, rec->coords, rec->params);
#endif
        if (i < VIEWS) {
            rec->sound = 0x80;
        }
    }
    g_Camera = RS_CAMS[0];
    for (i = 0; i < RIDERS; i++) {
        RiderStart *rec = &g_RiderStarts[i];
#if defined(RS_MATCH)
#ifdef OVL_VS
        s32 side = 0;
#else
        s32 side = g_LinkState == 2;
#endif
        s32 b = back;

        if (i != 0) {
            side = !side;
        }
        if (i == 1) {
            b = -(g_GoofyRiders[((s16 *)g_Race)[5]] != 0);
        }
        Rider_Init(g_Riders[i], RS_CAMS[i], b, 6, side ? 1 : -1, play);
        Rider_Restart(g_Riders[i], rec, 0, 0);
#elif defined(OVL_FREE)
        s32 b = back;

        if (i == 1) {
            b = -(g_GoofyRiders[((s16 *)g_Race)[g_Riders[1]->record.rule == 1 ? 5 : 0]] != 0);
        }
        Rider_Init(g_Riders[i], RS_CAMS[i], b, 6, 1, play);
        Rider_Restart(g_Riders[i], rec, 0, 0);
#else
        Rider_Init2(g_Riders[i], RS_CAMS[i], back, REC_TRACKS, 0, play);
        Rider_Restart2(g_Riders[i], rec, 0, 0);
#endif
    }
#ifdef OVL_FREE
    /* rider 2 is drawn from record 3, or from record 2 with rider 1's
       tables of 101 words copied */
    if (g_Riders[1]->record.rule == 1) {
        Rider_Restart(g_Riders[1], &g_RiderStarts[3], 0, 0);
    } else {
        Figure *from, *to;

        Rider_Restart(g_Riders[1], &g_RiderStarts[2], 0, 0);
        from = &g_Riders[0]->figure;
        to = &g_Riders[1]->figure;
        to->partNumbers = from->partNumbers;
        for (i = 0; i < 0x65; i++) {
            to->count[i] = from->count[i];
            to->start[i] = from->start[i];
            to->lists[i] = from->lists[i];
        }
    }
#endif
    talk = g_CourseTalks + mode * 0x1E;
    g_CourseTalk = talk;
    for (i = 0; i < 10; i++) {
        talk[i * 3 + 2] = ~talk[i * 3] >> 31;
    }
    g_UnusedTalk = -1;
    g_ScreenDarkness = 0;
    FADE(&g_FadeTile)
    SetDrawMode((DR_MODE *)&g_FadeMode, 0, 0, GetTPage(0, 1, 0, 0), 0);
    g_EndDarkness = 0;
    FADE(&g_LateFadeTile)
    SetDrawMode((DR_MODE *)&g_LateFadeMode, 0, 0, GetTPage(0, 2, 0, 0), 0);
    for (i = 5; i >= 0; i--) {
        g_PauseLines[i] = NULL;
    }
#ifdef OVL_TM
    g_PauseLines[2] = g_RetireText;
    g_PauseLines[5] = g_RestartText;
    g_PauseLines[3] = g_SelectText;
#else
    g_PauseLines[2] = g_ContinueText;
#ifdef RS_MATCH
    g_PauseLines[3] = g_RetireText;
#else
    g_PauseLines[5] = g_RetireText;
#endif
#if defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_BP)
    g_PauseLines[3] = g_RestartText;
    g_PauseLines[4] = g_SelectText;
#endif
#endif
    g_ShowTrickNames = trickNames;
#if defined(PORT) && !defined(OVL_TM) /* Big Air Master shows the name of the trick to do there */
    if (port_trick_names()) { /* cb2.ini */
        g_ShowTrickNames = -1;
    }
#endif
    g_SnowFalls = snow;
#if defined(OVL_HP) || defined(OVL_OMT)
    g_PiecesAhead = 0x12;
#elif defined(OVL_TM)
    g_PiecesAhead = 8;
#elif defined(OVL_VS)
    g_PiecesAhead = 5;
#else
    g_PiecesAhead = mode == 2 ? 6 : mode == 8 ? 0xA : 0xC;
#endif
#if defined(PORT) && !defined(OVL_TM) /* the board park is a closed place of its own */
    g_PiecesAhead = port_pieces_ahead(g_PiecesAhead);
#endif
    for (i = 0; i < 3; i++) {
        ((s16 *)g_NearScale)[i] = 0x1000;
        ((s16 *)g_FarScale)[i] = 0x1000 >> g_DepthShift;
    }
#ifndef OVL_SBC1
    for (i = 0; i < RIDERS; i++) {
        RS_SIZE[i] = g_Riders[i]->start->who == 5 ? 0xC00 : 0x1000;
    }
#endif
    for (i = 4; i >= 0; i--) {
        AROUND(&RS_LAP4)[i - 4] = 0;
    }
#if defined(RS_MATCH)
    g_LastCheckpoint = 0;
    switch (g_Race->rule) {
    case 0:
        g_ScoreKind = 2;
        break;
    case 1:
        g_ScoreKind = 1;
        break;
    case 2:
        g_ScoreKind = 3;
        break;
    default:
        g_ScoreKind = 4;
        break;
    }
    g_CatchUpSpeed = 0;
    g_CatchUpRider = ((s16 *)g_Race)[0xF] != 0;
#elif defined(OVL_BP)
    g_TrickPanelOn = 0;
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_SetUp);
#endif
#undef FADE
#undef RS_CAMS
#undef RS_RECS
#undef RS_FFB0
#undef RS_SIZE
#undef RS_BUFS
#undef RS_LAP4
#undef RS_MATCH
