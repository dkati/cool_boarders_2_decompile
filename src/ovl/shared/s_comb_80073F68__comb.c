typedef struct {
    s32 anim[2];  /* the first one, then the one that repeats */
    s32 which;
    s32 step;
    s32 base;
} S80073F68_P;
extern void s_comb_80069D40();  /* start a tune */
extern void s_comb_8005B8D0();
extern void s_comb_8005D774();
extern u32 s_comb_80075A68(void);
extern s32 s_comb_80075AFC(u32 pad);
extern u8 sd_comb_800A5D58;     /* how dark the picture is */
extern u16 sd_comb_8009FF76;    /* the buttons that go on */
extern int rand();
#define FADE s_comb_8005BB00
#define POSE_STEP s_comb_8007379C
#define VIEW_TURN s_comb_8005FB48
#define VIEW_MOVE s_comb_8005EDC4
extern void FADE(ShWidget *w, u8 v);
extern void POSE_STEP();
extern void VIEW_TURN();
extern void VIEW_MOVE();
#define W(p, o) (*(s32 *)((p) + (o)))

#ifdef NON_MATCHING
/* After a race of two: the riders pose while the camera goes round, the
   winner (result -1: the second rider, -2: the first) with another pose,
   until the panel at 0x7F0 is done; a button ends it early */
void s_comb_80073F68(u8 *r, u8 *r2, s32 result) {
    S80073F68_P pose[RIDERS];
    S80073F68_P *p;
    u8 *o;
    s32 i;
    u32 pad = 0, prev;
    u32 pad2 = 0, prev2;
    s32 time = 0;
    s32 tune;

    *(s16 *)(r + RO(0xCB0)) = 0;
    *(s16 *)(r + RO(0x4918)) = 0;
    if (r2 != NULL) {
        *(s16 *)(r2 + RO(0xCB0)) = 0;
        *(s16 *)(r2 + RO(0x4918)) = 0;
    }
    for (i = 0; i < RIDERS; i++) {
        pose[i].anim[0] = 0x5E;
        pose[i].anim[1] = 0x5F;
        pose[i].base = 0;
        pose[i].which = 0;
        pose[i].step = 1;
    }
    W(r, 0x7CC) = 0;
    W(r2, 0x7CC) = 0;
    if (result == -1) {
        W(r, 0x7D0) = 10;
        W(r2, 0x7D0) = 9;
        rand();
        tune = 0x17;
        pose[1].anim[0] = 0x5A;
        pose[1].anim[1] = 0x5B;
        pose[1].base = 0;
    } else if (result == -2) {
        W(r, 0x7D0) = 9;
        W(r2, 0x7D0) = 10;
        rand();
        tune = 0x15;
        pose[0].anim[0] = 0x5A;
        pose[0].anim[1] = 0x5B;
        pose[0].base = 0;
    } else {
        tune = 0x16;
        W(r, 0x7D0) = 11;
        W(r2, 0x7D0) = 11;
    }
    sd_comb_800A5D58 = 0;
    s_comb_80069D40(tune);
    do {
        prev = pad;
        prev2 = pad2;
        s_comb_8005B8D0();
        pad = s_comb_80075A68();
        pad2 = s_comb_80075AFC(pad);
        W(r, 0x28) = pad;
        if (r2 != NULL) {
            W(r2, 0x28) = pad2;
        }
        FADE((ShWidget *)sd_comb_800A5D0C[0], sd_comb_800A5D58);
        for (i = 0; i < RIDERS; i++) {
            p = &pose[i];
            o = sd_comb_800A5B10[i];
            if (W(o, 0x6C4) == p->anim[0] + p->base && W(o, 0x6C0) == -1) {
                p->which = 1;
                p->step = 2;
            }
            POSE_STEP(o, p->anim[p->which] + pose[0].base, p->step, 0);
        }
        VIEW_TURN(2, -1);
        VIEW_MOVE(r, *(s32 *)(r + 0x1E0));
        s_comb_8005D774(5, 5, -1);
        if (((pad ^ prev) & pad & sd_comb_8009FF76) != 0 && time < 180) {
            time = 180;
        }
        if (((pad2 ^ prev2) & pad2 & sd_comb_8009FF76) != 0 && time < 180) {
            time = 180;
        }
        if (time == 180) {
            W(r, 0x7F0) = 0;
        }
        time++;
    } while (W(r, 0x7F0) != -2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80073F68);
#endif
#undef W
#undef FADE
#undef POSE_STEP
#undef VIEW_TURN
#undef VIEW_MOVE
#undef TUNE
#undef TURN_BY
#undef TIMED_POSE
