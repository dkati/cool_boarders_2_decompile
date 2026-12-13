extern s32 g_RaceEnd;
extern s32 g_RaceClock;
extern s32 sd_comb_80099ED0;
extern s32 sd_comb_80099ED4;
extern s16 *sd_comb_800A4A34;    /* the announcer's lines of this course */
extern u8 sd_comb_800A5D90;
extern ShTile sd_comb_800A4A40;  /* the two halves of fading the screen */
extern ShTile sd_comb_800A4A50;
extern ShPrim3 sd_comb_800A4A60;
extern ShPrim3 sd_comb_800A4A6C;
extern u8 sd_comb_800A5D58;
extern u8 *sd_comb_800A5EE0[6];
extern s16 sd_omt_8009AC60;      /* half pipe or not */
extern s32 sd_omt_8009ACA8;      /* draw the snow particles */
extern s32 sd_comb_800A5D64;     /* how many triangles ahead are drawn */
extern u8 sd_comb_8009FF78[], sd_comb_8009FF80[]; /* screen scales near / far */
extern void *g_Camera;   /* the camera in use */
extern s32 D_80058E10, D_80058E18; /* screen size */
extern u16 GetTPage(int tp, int abr, int x, int y);
extern u32 s_comb_8005B968(u32 n, s32 mode);
extern void s_comb_8005BA08(s32 arg0);
extern void s_comb_8005BBD8(s32 split);
extern void s_comb_8006406C();
/* a black tile over the whole screen, half see-through */
#define FADE(p)                    \
    ((u8 *)&(p)->tag)[3] = 3;      \
    (p)->code = 0x62;              \
    (p)->r = (p)->g = (p)->b = 0;  \
    (p)->x = -D_80058E10 / 2;      \
    (p)->y = -D_80058E18 / 2;      \
    (p)->w = D_80058E10;           \
    (p)->h = D_80058E18;
#define RS_FFB0 -1
#define RS_BUFS sd_bp_8009E928
extern S8005FBB0 *sd_sbc1_80090BFC;
extern s16 D_8008CE1C[];     /* boards: [second half of the game][course][rider] */
extern u8 g_Racers[];      /* the 8 riders' records of 0x1288 bytes */
extern u8 *g_Riders[3];
extern s32 sd_bp_80097BA8;
extern u8 *g_PlacePace;
extern u8 D_8008E7D0[], D_8008E7E0[];
extern u8 *g_Forks;       /* the places where riders can meet */
extern s32 g_ForkCount;       /* how many */
extern u8 D_8008ECB8[], D_8008ECD0[], D_8008ECE8[], D_8008ED00[], D_8008ED10[];
extern s16 D_8008E7F8[];     /* 10 lines of 3 per course */
extern s32 D_8009A4E8;
extern u8 D_8008CF5C[], D_8008CF68[], D_8008CF70[];
extern s32 D_8009A52C[];     /* 5 lap times */
extern void Rider_FillStart2();
extern void Rider_Init(u8 *r, u8 *cam, s32 back, s16 a3, s32 side, s32 b5);
extern void Rider_Restart2(u8 *r, u8 *rec, s32 reset, s32 from);
extern void Race_SetPlaces2(void);
extern void *sd_bp_8009E928[1][2];
extern void *g_Cameras2[3];
extern void Racers_PickNeighbours();
extern void Racers_RunAhead();
extern void Rider_PutAtStart();

#ifdef NON_MATCHING
/* Set up a race, SBC2's version: eight riders, three of them drawn as full
   models, with the results of the races so far deciding who is how fast */
void Race_SetUp(s32 mode, s32 back, s16 halfpipe, s32 snow, s32 play) {
    s16 boards[0xA0];
    s32 i, n;
    s16 *talk;
    s32 me = g_Race->rider;

    memcpy(boards, D_8008CE1C, sizeof(boards));
    g_RaceEnd = 0;
    s_comb_8005B968(0, 0);
    g_RaceClock = RS_FFB0;
    s_comb_8005BA08(2);
    sd_comb_80099ED4 = 0;
    s_comb_8006406C(&sd_comb_800A49E4[0][0], RS_BUFS[0][0], 0xB);
    s_comb_8006406C(&sd_comb_800A49E4[0][1], RS_BUFS[0][1], 0xB);
    s_comb_8005BBD8(0);
    n = 0;
    for (i = 0; i < 8; i++) {
        u8 *rec = g_Racers + i * 0x1288;
        s32 who, board;

        if (i == 0) {
            who = me;
            board = sd_sbc1_80090BFC->e[who].unk0;
        } else {
            if (n == me) {
                n++;
            }
            who = n++;
            board = boards[sd_bp_80097BA8 * 0x50 + sd_sbc1_80090BFC->unk0 * 8 + n];
        }
        Rider_FillStart2(rec, i, i != 0 ? ~who : who, board, sd_sbc1_80090BFC->e[who].unk90 * 30 / 1000 + 0x10E,
                      rec + 0x80, rec + 0x380, rec + 0xD80);
        if (i == 0) {
            rec[0x5B] = 0x80;
        }
    }
    g_Camera = g_Cameras2[0];
    for (i = 0; i < 3; i++) {
        Rider_Init(g_Riders[i], g_Cameras2[i], back, 6, i == 0 ? -1 : 1, play);
        Rider_Restart2(g_Riders[i], g_Racers + i * 0x1288, 0, 0);
    }
    g_PlacePace = sd_bp_80097BA8 != 0 ? D_8008E7E0 : D_8008E7D0;
    Race_SetPlaces2();
    Racers_PickNeighbours();
    Racers_RunAhead();
    for (i = 0; i < 3; i++) {
        s16 place = *(s16 *)(*(u8 **)(g_Riders[i] + 0x4928) + 0x58);

        Rider_PutAtStart(g_Riders[i], mode, place % 2 != 0 ? -1 : 1);
    }
    switch (mode) {
    case 5:
        g_Forks = D_8008ECB8;
        g_ForkCount = 3;
        break;
    case 8:
        g_Forks = D_8008ECD0;
        g_ForkCount = 3;
        break;
    case 6:
        g_Forks = D_8008ECE8;
        g_ForkCount = 3;
        break;
    case 0:
        g_Forks = D_8008ED00;
        g_ForkCount = 2;
        break;
    case 9:
        g_Forks = D_8008ED10;
        g_ForkCount = 0xB;
        break;
    }
    talk = D_8008E7F8 + mode * 0x1E;
    sd_comb_800A4A34 = talk;
    for (i = 0; i < 10; i++) {
        talk[i * 3 + 2] = ~talk[i * 3] >> 31;
    }
    D_8009A4E8 = -1;
    sd_comb_800A5D90 = 0;
    FADE(&sd_comb_800A4A40)
    SetDrawMode((DR_MODE *)&sd_comb_800A4A60, 0, 0, GetTPage(0, 1, 0, 0), 0);
    sd_comb_800A5D58 = 0;
    FADE(&sd_comb_800A4A50)
    SetDrawMode((DR_MODE *)&sd_comb_800A4A6C, 0, 0, GetTPage(0, 2, 0, 0), 0);
    for (i = 5; i >= 0; i--) {
        sd_comb_800A5EE0[i] = NULL;
    }
    sd_comb_800A5EE0[2] = D_8008CF5C;
    sd_comb_800A5EE0[5] = D_8008CF68;
    sd_comb_800A5EE0[3] = D_8008CF70;
    sd_omt_8009AC60 = halfpipe;
    sd_omt_8009ACA8 = snow;
    sd_comb_800A5D64 = mode == 2 ? 6 : mode == 8 ? 0xA : 0xC;
    for (i = 0; i < 3; i++) {
        ((s16 *)sd_comb_8009FF78)[i] = 0x1000;
        ((s16 *)sd_comb_8009FF80)[i] = 0x1000 >> sd_comb_80099ED0;
    }
    for (i = 4; i >= 0; i--) {
        D_8009A52C[i] = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_SetUp);
#endif
#undef FADE
#undef RS_FFB0
#undef RS_BUFS
