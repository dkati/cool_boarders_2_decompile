/* for: bp comb free hp omt sbc1 sbc2 tm */
#if defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT)
#define SKY_COLOURS sd_free_800981BC
#define SLOW_REPLAY
#else
#define SKY_COLOURS sd_comb_8009A2D8
#endif
extern u8 SKY_COLOURS[][8]; /* sky colour of each course */
extern s32 sd_comb_8009FFB4; /* screen refreshes per frame */
extern s16 sd_comb_800A4A14[10];
extern s16 sd_comb_800A4A3C;
extern u8 *sd_comb_800A5B10[3];
extern void s_comb_8005F23C();
extern s32 s_comb_8005D910();
extern void s_comb_80080808();
extern void s_comb_8005DE24(ShWidget *w, s32 a1, RECT *r, u8 cr, u8 cg, u8 cb);
extern void GsSwapDispBuff();
extern void GsSetOffset();
extern void GsSetClip();
extern void GsSortClear();

#ifdef NON_MATCHING
/* Draw one frame of the race and show the one before */
void s_comb_8005D774(s32 paused, s32 mode, s32 draw) {
    s32 view;
    u8 *c;

    s_comb_8005F23C(sd_comb_800A5D0C[0], sd_comb_800A5B10[0], paused, mode);
    view = s_comb_8005D910((s32)sd_comb_800A5D0C[0], 0, paused, mode, draw);
#ifndef OVL_BP
    if (paused == mode) {
        s_comb_80080808();
    }
#endif
#ifdef SLOW_REPLAY
    if (mode == 3 && *(s16 *)(sd_comb_800A5B10[0] + 0x96) == 0) {
        sd_comb_8009FFB4 = 2;
    }
#endif
    VSync(sd_comb_8009FFB4);
    ResetGraph(1);
    GsSwapDispBuff();
    GsSetOffset(sd_comb_800A4A14[0], sd_comb_800A4A14[1]);
    GsSetClip(&sd_comb_800A4A14[2]);
    if (view == -1) {
        c = SKY_COLOURS[sd_comb_800A4A3C];
        GsSortClear(c[0], c[1], c[2], sd_comb_800A5D0C[0]);
    } else {
        s_comb_8005DE24((ShWidget *)sd_comb_800A5D0C[0], 0, (RECT *)&sd_comb_800A4A14[2], 0, 0, 0);
    }
    DrawOTag((u_long *)(sd_comb_800A5D0C[0]->org + 0x7FF));
    Speech_Update();
    SoundQueue_Play();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005D774);
#endif
#undef SKY_COLOURS
#undef SLOW_REPLAY
