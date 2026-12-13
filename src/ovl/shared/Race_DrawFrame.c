/* for: bp comb free hp omt sbc1 sbc2 tm */
#if defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT)
#define SKY_COLOURS sd_free_800981BC
#define SLOW_REPLAY
#else
#define SKY_COLOURS sd_comb_8009A2D8
#endif
extern u8 SKY_COLOURS[][8]; /* sky colour of each course */
extern s32 g_RefreshesPerFrame; /* screen refreshes per frame */
extern s16 sd_comb_800A4A14[10];
extern s16 sd_comb_800A4A3C;
extern u8 *g_Riders[3];
extern void Hud_DrawSigns();
extern s32 Rider_DrawView();
extern void s_comb_80080808();
extern void Screen_DrawBox(ShWidget *w, s32 a1, RECT *r, u8 cr, u8 cg, u8 cb);
extern void GsSwapDispBuff();
extern void GsSetOffset();
extern void GsSetClip();
extern void GsSortClear();

#ifdef NON_MATCHING
/* Draw one frame of the race and show the one before */
void Race_DrawFrame(s32 paused, s32 mode, s32 draw) {
    s32 view;
    u8 *c;

    Hud_DrawSigns(sd_comb_800A5D0C[0], g_Riders[0], paused, mode);
    view = Rider_DrawView((s32)sd_comb_800A5D0C[0], 0, paused, mode, draw);
#ifndef OVL_BP
    if (paused == mode) {
        s_comb_80080808();
    }
#endif
#ifdef SLOW_REPLAY
    if (mode == 3 && *(s16 *)(g_Riders[0] + 0x96) == 0) {
        g_RefreshesPerFrame = 2;
    }
#endif
    VSync(g_RefreshesPerFrame);
    ResetGraph(1);
    GsSwapDispBuff();
    GsSetOffset(sd_comb_800A4A14[0], sd_comb_800A4A14[1]);
    GsSetClip(&sd_comb_800A4A14[2]);
    if (view == -1) {
        c = SKY_COLOURS[sd_comb_800A4A3C];
        GsSortClear(c[0], c[1], c[2], sd_comb_800A5D0C[0]);
    } else {
        Screen_DrawBox((ShWidget *)sd_comb_800A5D0C[0], 0, (RECT *)&sd_comb_800A4A14[2], 0, 0, 0);
    }
    DrawOTag((u_long *)(sd_comb_800A5D0C[0]->org + 0x7FF));
    Speech_Update();
    SoundQueue_Play();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_DrawFrame);
#endif
#undef SKY_COLOURS
#undef SLOW_REPLAY
