typedef struct {
    s32 anim[2];  /* the first one, then the one that repeats */
    s32 which;
    s32 step;
    s32 base;
} S80073F68_P;
extern void Speaker_Say();  /* start a tune */
extern void Race_StartFrame();
extern void Race_DrawFrame();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern u8 sd_comb_800A5D58;     /* how dark the picture is */
extern u16 g_ButtonStart;    /* the buttons that go on */
extern int rand();
#define FADE Screen_FadeLate
#define POSE_STEP Rider_SetPose
#define VIEW_TURN Race_MeasureSpeeds
#define VIEW_MOVE Rider_UpdateBoardSound
extern void FADE(ShWidget *w, u8 v);
extern void POSE_STEP();
extern void VIEW_TURN();
extern void VIEW_MOVE();
#define W(p, o) (*(s32 *)((p) + (o)))

#ifdef NON_MATCHING
/* After a race of two: the riders pose while the camera goes round, the
   winner (result -1: the second rider, -2: the first) with another pose,
   until the panel of RIDER_RESULT_SIGN is done; a button ends it early */
void Rider_PoseAtEnd(u8 *r, u8 *r2, s32 result) {
    S80073F68_P pose[RIDERS];
    S80073F68_P *p;
    u8 *o;
    s32 i;
    u32 pad = 0, prev;
    u32 pad2 = 0, prev2;
    s32 time = 0;
    s32 tune;

    *(s16 *)(r + RIDER_TILT) = 0;
    *(s16 *)(r + RIDER_COUNT_FALLS) = 0;
    if (r2 != NULL) {
        *(s16 *)(r2 + RIDER_TILT) = 0;
        *(s16 *)(r2 + RIDER_COUNT_FALLS) = 0;
    }
    for (i = 0; i < RIDERS; i++) {
        pose[i].anim[0] = 0x5E;
        pose[i].anim[1] = 0x5F;
        pose[i].base = 0;
        pose[i].which = 0;
        pose[i].step = 1;
    }
    W(r, RIDER_BIG_WORD) = 0;
    W(r2, RIDER_BIG_WORD) = 0;
    if (result == -1) {
        W(r, RIDER_BIG_WORD_KIND) = 10;
        W(r2, RIDER_BIG_WORD_KIND) = 9;
        rand();
        tune = 0x17;
        pose[1].anim[0] = 0x5A;
        pose[1].anim[1] = 0x5B;
        pose[1].base = 0;
    } else if (result == -2) {
        W(r, RIDER_BIG_WORD_KIND) = 9;
        W(r2, RIDER_BIG_WORD_KIND) = 10;
        rand();
        tune = 0x15;
        pose[0].anim[0] = 0x5A;
        pose[0].anim[1] = 0x5B;
        pose[0].base = 0;
    } else {
        tune = 0x16;
        W(r, RIDER_BIG_WORD_KIND) = 11;
        W(r2, RIDER_BIG_WORD_KIND) = 11;
    }
    sd_comb_800A5D58 = 0;
    Speaker_Say(tune);
    do {
        prev = pad;
        prev2 = pad2;
        Race_StartFrame();
        pad = RacePads_Read();
        pad2 = RacePads_Swap(pad);
        W(r, RIDER_KEYS) = pad;
        if (r2 != NULL) {
            W(r2, RIDER_KEYS) = pad2;
        }
        FADE((ShWidget *)sd_comb_800A5D0C[0], sd_comb_800A5D58);
        for (i = 0; i < RIDERS; i++) {
            p = &pose[i];
            o = g_Riders[i];
            if (W(o, RIDER_POSE) == p->anim[0] + p->base && W(o, RIDER_FRAMES_LEFT) == -1) {
                p->which = 1;
                p->step = 2;
            }
            POSE_STEP(o, p->anim[p->which] + pose[0].base, p->step, 0);
        }
        VIEW_TURN(2, -1);
        VIEW_MOVE(r, *(s32 *)(r + RIDER_MOVED));
        Race_DrawFrame(5, 5, -1);
        if (((pad ^ prev) & pad & g_ButtonStart) != 0 && time < 180) {
            time = 180;
        }
        if (((pad2 ^ prev2) & pad2 & g_ButtonStart) != 0 && time < 180) {
            time = 180;
        }
        if (time == 180) {
            W(r, RIDER_RESULT_SIGN) = 0;
        }
        time++;
    } while (W(r, RIDER_RESULT_SIGN) != -2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PoseAtEnd);
#endif
#undef W
#undef FADE
#undef POSE_STEP
#undef VIEW_TURN
#undef VIEW_MOVE
#undef TUNE
#undef TURN_BY
#undef TIMED_POSE
