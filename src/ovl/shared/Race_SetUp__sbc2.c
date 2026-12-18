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
extern s32 g_PiecesAhead;     /* how many triangles ahead are drawn */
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
#define RS_FFB0 -1
#define RS_BUFS g_DrawTableMemory2
extern ShContest *g_Contest;
extern s16 g_ChampBoards[];     /* boards: [second half of the game][course][rider] */
extern RiderStart g_Racers[8];
extern Rider *g_Riders[RIDERS];
extern s32 g_HardMode2;
extern u8 *g_PlacePace;
extern u8 g_PlacePaceEasy[], g_PlacePaceHard[];
extern u8 *g_Forks;       /* the places where riders can meet */
extern s32 g_ForkCount;       /* how many */
extern u8 g_ForksA[], g_ForksB[], g_ForksC[], g_ForksD[], g_ForksE[];
extern s16 g_CourseTalks2[];     /* 10 lines of 3 per course */
extern s32 g_UnusedTalk2;
extern u8 g_ChampContinueText[], g_ChampExitText[], g_ChampRetireText[];
extern s32 g_LeaderTimes[];     /* times of the leader */
extern void Rider_FillStart2();
extern void Rider_Init(Rider *r, Camera *cam, s32 back, s16 a3, s32 side, s32 b5);
extern void Rider_Restart2(Rider *r, RiderStart *rec, s32 reset, s32 from);
extern void Race_SetPlaces2(void);
extern void *g_DrawTableMemory2[1][2];
extern void *g_Cameras2[3];
extern void Racers_PickNeighbours();
extern void Racers_RunAhead();
extern void Rider_PutAtStart();

#ifdef NON_MATCHING
/* Set up a race, SBC2's version: eight riders, three of them drawn as full
   models, with the results of the races so far deciding who is how fast */
#ifdef PORT
static void _contest_words(void);
#endif

void Race_SetUp(s32 mode, s32 back, s16 trickNames, s32 snow, s32 play) {
    s16 boards[0xA0];
    s32 i, n;
    s16 *talk;
    s32 me = g_Race->rider;

    memcpy(boards, g_ChampBoards, sizeof(boards));
    g_RaceEnd = 0;
    TimeLimit_Change(0, 0);
    g_RaceClock = RS_FFB0;
    Race_SetFrameRate(2);
    g_ScratchUsed = 0;
    DrawTable_Init(&g_DrawTables[0][0], RS_BUFS[0][0], 0xB);
    DrawTable_Init(&g_DrawTables[0][1], RS_BUFS[0][1], 0xB);
    Screen_SetLayout(0);
    n = 0;
    for (i = 0; i < 8; i++) {
        RiderStart *rec = &g_Racers[i];
        s32 who, board;

        if (i == 0) {
            who = me;
            board = g_Contest->e[who].board;
        } else {
            if (n == me) {
                n++;
            }
            who = n++;
            board = boards[g_HardMode2 * 0x50 + g_Contest->round * 8 + n];
        }
        Rider_FillStart2(rec, i, i != 0 ? ~who : who, board, g_Contest->e[who].sum * 30 / 1000 + 0x10E,
                      rec->parts, rec->coords, rec->params);
        if (i == 0) {
            rec->sound = 0x80;
        }
    }
    g_Camera = g_Cameras2[0];
    for (i = 0; i < 3; i++) {
        Rider_Init(g_Riders[i], g_Cameras2[i], back, 6, i == 0 ? -1 : 1, play);
        Rider_Restart2(g_Riders[i], &g_Racers[i], 0, 0);
    }
    g_PlacePace = g_HardMode2 != 0 ? g_PlacePaceHard : g_PlacePaceEasy;
    Race_SetPlaces2();
    Racers_PickNeighbours();
    Racers_RunAhead();
    for (i = 0; i < 3; i++) {
        s16 place = g_Riders[i]->start->place;

        Rider_PutAtStart(g_Riders[i], mode, place % 2 != 0 ? -1 : 1);
    }
    switch (mode) {
    case 5:
        g_Forks = g_ForksA;
        g_ForkCount = 3;
        break;
    case 8:
        g_Forks = g_ForksB;
        g_ForkCount = 3;
        break;
    case 6:
        g_Forks = g_ForksC;
        g_ForkCount = 3;
        break;
    case 0:
        g_Forks = g_ForksD;
        g_ForkCount = 2;
        break;
    case 9:
        g_Forks = g_ForksE;
        g_ForkCount = 0xB;
        break;
    }
    talk = g_CourseTalks2 + mode * 0x1E;
    g_CourseTalk = talk;
    for (i = 0; i < 10; i++) {
        talk[i * 3 + 2] = ~talk[i * 3] >> 31;
    }
    g_UnusedTalk2 = -1;
    g_ScreenDarkness = 0;
    FADE(&g_FadeTile)
    SetDrawMode((DR_MODE *)&g_FadeMode, 0, 0, GetTPage(0, 1, 0, 0), 0);
    g_EndDarkness = 0;
    FADE(&g_LateFadeTile)
    SetDrawMode((DR_MODE *)&g_LateFadeMode, 0, 0, GetTPage(0, 2, 0, 0), 0);
    for (i = 5; i >= 0; i--) {
        g_PauseLines[i] = NULL;
    }
    g_PauseLines[2] = g_ChampContinueText;
    g_PauseLines[5] = g_ChampExitText;
    g_PauseLines[3] = g_ChampRetireText;
    g_ShowTrickNames = trickNames;
#ifdef PORT
    if (port_trick_names()) { /* cb2.ini */
        g_ShowTrickNames = -1;
    }
#endif
    g_SnowFalls = snow;
    g_PiecesAhead = mode == 2 ? 6 : mode == 8 ? 0xA : 0xC;
#ifdef PORT
    g_PiecesAhead = port_pieces_ahead(g_PiecesAhead);
#endif
    for (i = 0; i < 3; i++) {
        ((s16 *)g_NearScale)[i] = 0x1000;
        ((s16 *)g_FarScale)[i] = 0x1000 >> g_DepthShift;
    }
    for (i = 4; i >= 0; i--) {
        g_LeaderTimes[i] = 0;
    }
#ifdef PORT
    if (g_SetupBlock.trickContest != 0) {
        _contest_words(); /* the free ride's words of the points of a jump (trick_contest.h) */
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_SetUp);
#endif
#undef FADE
#undef RS_FFB0
#undef RS_BUFS
