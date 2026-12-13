/* for: comb vs */
/* what the announcer says: player 1 lost, won, nobody won */
#ifdef OVL_VS
#define SAY_LOST 7
#define SAY_WON 7
#define SAY_DRAW 8
#else
#define SAY_LOST 0x17
#define SAY_WON 0x15
#define SAY_DRAW 0x16
#endif
extern void Speaker_Say();
extern void Race_StartFrame();
extern void Race_DrawFrame();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern u8 g_EndDarkness;     /* how dark the picture is */
extern int rand();
#define FADE Screen_FadeLate
#define POSE_STEP Rider_SetPose
#define VIEW_TURN Race_MeasureSpeeds
#define VIEW_MOVE Rider_UpdateBoardSound
extern void FADE(DrawTable *w, u8 v);
extern void POSE_STEP();
extern void VIEW_TURN();
extern void VIEW_MOVE();

#ifdef NON_MATCHING
/* After a race of two: the riders pose while the camera goes round, the
   winner (result -1: the second rider, -2: the first) with another pose,
   until the panel of resultSign is done; a button ends it early */
void Rider_PoseAtEnd(Rider *r, Rider *r2, s32 result) {
    EndPose pose[RIDERS];
    EndPose *p;
    Rider *o;
    s32 i;
    u32 pad = 0, prev;
    u32 pad2 = 0, prev2;
    s32 time = 0;
    s32 tune;

    r->tilt = 0;
    r->countFalls = 0;
    if (r2 != NULL) {
        r2->tilt = 0;
        r2->countFalls = 0;
    }
    for (i = 0; i < RIDERS; i++) {
        pose[i].anim[0] = 0x5E;
        pose[i].anim[1] = 0x5F;
        pose[i].base = 0;
        pose[i].which = 0;
        pose[i].step = 1;
    }
    r->bigWord = 0;
    r2->bigWord = 0;
    if (result == -1) {
        r->bigWordKind = 10;
        r2->bigWordKind = 9;
        rand();
        tune = SAY_LOST;
        pose[1].anim[0] = 0x5A;
        pose[1].anim[1] = 0x5B;
        pose[1].base = 0;
    } else if (result == -2) {
        r->bigWordKind = 9;
        r2->bigWordKind = 10;
        rand();
        tune = SAY_WON;
        pose[0].anim[0] = 0x5A;
        pose[0].anim[1] = 0x5B;
        pose[0].base = 0;
    } else {
        tune = SAY_DRAW;
        r->bigWordKind = 11;
        r2->bigWordKind = 11;
    }
    g_EndDarkness = 0;
    Speaker_Say(tune);
    do {
        prev = pad;
        prev2 = pad2;
        Race_StartFrame();
        pad = RacePads_Read();
        pad2 = RacePads_Swap(pad);
        r->now.keys = pad;
        if (r2 != NULL) {
            r2->now.keys = pad2;
        }
        FADE(g_DrawTable[0], g_EndDarkness);
        for (i = 0; i < RIDERS; i++) {
            p = &pose[i];
            o = g_Riders[i];
            if (o->figure.pose == p->anim[0] + p->base && o->figure.framesLeft == -1) {
                p->which = 1;
                p->step = 2;
            }
            POSE_STEP(o, p->anim[p->which] + pose[0].base, p->step, 0);
        }
        VIEW_TURN(2, -1);
        VIEW_MOVE(r, r->moved);
        Race_DrawFrame(5, 5, -1);
        if (((pad ^ prev) & pad & g_Buttons[15]) != 0 && time < 180) {
            time = 180;
        }
        if (((pad2 ^ prev2) & pad2 & g_Buttons[15]) != 0 && time < 180) {
            time = 180;
        }
        if (time == 180) {
            r->resultSign = 0;
        }
        time++;
    } while (r->resultSign != -2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PoseAtEnd);
#endif
#undef FADE
#undef POSE_STEP
#undef VIEW_TURN
#undef VIEW_MOVE
#undef SAY_LOST
#undef SAY_WON
#undef SAY_DRAW
