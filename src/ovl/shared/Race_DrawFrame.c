/* for: bp comb free hp omt sbc1 sbc2 tm */
#if defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT)
#define SKY_COLOURS g_BackColours2
#define SLOW_REPLAY
#else
#define SKY_COLOURS g_BackColours
#endif
extern SkyColours SKY_COLOURS[];
extern s32 g_RefreshesPerFrame; /* screen refreshes per frame */
extern s16 g_ScreenLayout[10];
extern s16 g_BackCourse;
extern Rider *g_Riders[RIDERS];
extern void Hud_DrawSigns();
extern s32 Rider_DrawView();
extern void Scenery_ScrollStrip();
extern void Screen_DrawBox(DrawTable *w, s32 a1, RECT *r, u8 cr, u8 cg, u8 cb);
extern void GsSwapDispBuff();
extern void GsSetOffset();
extern void GsSetClip();
extern void GsSortClear();
#ifdef PORT
extern void port_wide_frame(void); /* port/gpu.c */
extern void port_hud_wide(void *from, void *to); /* port/gpu.c: the panels to the edges of the wide picture */
#endif

#ifdef NON_MATCHING
/* Draw one frame of the race and show the one before */
void Race_DrawFrame(s32 paused, s32 mode, s32 draw) {
    s32 view;
    u8 *c;

#ifdef PORT
    u32 *hud = g_NextPrim;
#endif
    Hud_DrawSigns(g_DrawTable[0], g_Riders[0], paused, mode);
#ifdef PORT
    port_hud_wide(hud, g_NextPrim);
#endif
    view = Rider_DrawView(g_DrawTable[0], 0, paused, mode, draw);
#ifndef OVL_BP
    if (paused == mode) {
        Scenery_ScrollStrip();
    }
#endif
#ifdef SLOW_REPLAY
    if (mode == 3 && g_Riders[0]->last.air == 0) {
        g_RefreshesPerFrame = 2;
    }
#endif
    VSync(g_RefreshesPerFrame);
    ResetGraph(1);
    GsSwapDispBuff();
#ifdef PORT
    port_wide_frame();
#endif
    GsSetOffset(g_ScreenLayout[0], g_ScreenLayout[1]);
    GsSetClip(&g_ScreenLayout[2]);
    if (view == -1) {
        c = SKY_COLOURS[g_BackCourse].back;
        GsSortClear(c[0], c[1], c[2], g_DrawTable[0]);
    } else {
        Screen_DrawBox(g_DrawTable[0], 0, (RECT *)&g_ScreenLayout[2], 0, 0, 0);
    }
    DrawOTag((u_long *)(g_DrawTable[0]->org + 0x7FF));
    Speech_Update();
    SoundQueue_Play();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_DrawFrame);
#endif
#undef SKY_COLOURS
#undef SLOW_REPLAY
