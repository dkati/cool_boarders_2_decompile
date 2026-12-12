/* for: bp free hp omt sbc1 sbc2 tm */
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
#if defined(OVL_SBC1) || defined(OVL_SBC2) || defined(OVL_TM)
#define TIMED_POSE
extern u16 sd_comb_8009FF76;    /* the buttons that go on */
#endif
#define TUNE BY_TUNE
#if defined(OVL_BP) || defined(OVL_FREE)
#define BY_TUNE 0x14
#elif defined(OVL_SBC2)
#define BY_TUNE 0x21
#elif defined(OVL_TM)
#define BY_TUNE 0xC
#else
#define BY_TUNE -1 /* none */
#endif
#if defined(OVL_OMT) || defined(OVL_SBC1) || defined(OVL_TM)
#define TURN_BY 0
#else
#define TURN_BY -1
#endif
#ifdef OVL_TM
#define FADE s_comb_8005BA28
#else
#define FADE s_comb_8005BB00
#endif
#if defined(OVL_HP) || defined(OVL_FREE)
#define POSE_STEP s_comb_8007379C
#else
#define POSE_STEP s_bp_80071D78
#endif
#if defined(OVL_FREE) || defined(OVL_SBC2)
#define VIEW_TURN s_comb_8005FB48
#else
#define VIEW_TURN s_bp_8005F024
#endif
#ifdef OVL_FREE
#define VIEW_MOVE s_comb_8005EDC4
#else
#define VIEW_MOVE s_bp_8005E700
#endif
extern void FADE(ShWidget *w, u8 v);
extern void POSE_STEP();
extern void VIEW_TURN();
extern void VIEW_MOVE();
#define W(p, o) (*(s32 *)((p) + (o)))

#ifdef NON_MATCHING
/* After the race: the riders pose while the camera goes round, with a
   tune. Some overlays wait for the panel (W(r, 0x7EC) = -2), the others
   three seconds or a button, and then go dark. */
void s_comb_80073F68(u8 *r, u8 *r2) {
    S80073F68_P pose[RIDERS];
    S80073F68_P *p;
    u8 *o;
    s32 i;
    u32 pad;
    s32 other;
#ifdef TIMED_POSE
    u32 prev = 0;
    s32 time = 0;
#endif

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
    W(r, 0x7EC) = 0;
    sd_comb_800A5D58 = 0;
    s_comb_80069D40(TUNE);
#ifdef TIMED_POSE
    pad = 0;
    for (;; time++) {
        prev = pad;
#else
    do {
#endif
        s_comb_8005B8D0();
        pad = s_comb_80075A68();
        other = s_comb_80075AFC(pad);
        W(r, 0x28) = pad;
        if (r2 != NULL) {
            W(r2, 0x28) = other;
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
        VIEW_TURN(2, TURN_BY);
        VIEW_MOVE(r, *(s32 *)(r + 0x1E0));
        s_comb_8005D774(5, 5, -1);
#ifdef TIMED_POSE
        if (((pad ^ prev) & pad & sd_comb_8009FF76) != 0 && time < 180) {
            time = 180;
        }
        if (sd_comb_800A5D58 == 0xFF) {
            break;
        }
        if (time >= 180) {
            sd_comb_800A5D58 = sd_comb_800A5D58 + 5 < 0x100 ? sd_comb_800A5D58 + 5 : 0xFF;
        }
    }
#else
    } while (W(r, 0x7EC) != -2);
#endif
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
#undef BY_TUNE
