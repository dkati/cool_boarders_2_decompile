/* for: vs */
extern SkyColours g_BackColours[];
extern s32 g_RefreshesPerFrame; /* screen refreshes per frame */
extern s16 g_BackCourse;
extern void Screen_SetLayout(s32 split);
extern void Hud_DrawSigns();
extern s32 Rider_DrawView();
extern void Screen_DrawBox(DrawTable *w, s32 a1, RECT *r, u8 cr, u8 cg, u8 cb);
extern void GsSwapDispBuff();
extern void GsSetOffset();
extern void GsSetClip();
#ifdef PORT
extern void port_wide_frame(void); /* port/gpu.c */
extern s32 port_view_shift(s32 x, s32 w); /* port/video.c: the middle of a view in the wide picture */
#define VIEW_SHIFT(r) port_view_shift((r)->x, (r)->w)
#else
#define VIEW_SHIFT(r) 0
#endif

#ifdef NON_MATCHING
/* Draw one frame of the race for two players, each in his own view, and show the one before.
   SELECT of either player puts the views side by side or one above the other. */
void Race_DrawFrame(s32 paused, s32 mode, s32 draw) {
    s32 view[VIEWS];
    s32 i, change = 0;

    if (paused == mode) {
        for (i = 0; i < VIEWS; i++) {
            Rider *r = g_Riders[i];

            change |= (r->last.keys ^ r->last2.keys) & r->last.keys & g_Buttons[10];
        }
        if (change != 0) {
            g_SplitKind = g_SplitKind == 2 ? 1 : 2;
            Screen_SetLayout(g_SplitKind);
        }
    }
    Hud_DrawSigns(g_DrawTable[0], g_Riders[0], paused, mode);
    for (i = 0; i < VIEWS; i++) {
        view[i] = Rider_DrawView(g_ViewTables[i], i, paused, mode, draw);
    }
    VSync(g_RefreshesPerFrame);
    ResetGraph(1);
    GsSwapDispBuff();
#ifdef PORT
    port_wide_frame();
#endif
    for (i = 0; i < VIEWS; i++) {
        RECT *area = &g_ScreenLayout.rect[i];
        u8 *c = g_BackColours[g_BackCourse].back;

        GsSetOffset(g_ScreenLayout.centre[i][0] + VIEW_SHIFT(area), g_ScreenLayout.centre[i][1]);
        GsSetClip(area);
        if (view[i] == -1) {
            Screen_DrawBox(g_ViewTables[i], i, area, c[0], c[1], c[2]);
        } else {
            Screen_DrawBox(g_ViewTables[i], i, area, 0, 0, 0);
        }
        DrawOTag((u_long *)(g_ViewTables[i]->org + 0x7FF));
    }
    GsSetOffset(g_ScreenCentre[0] + VIEW_SHIFT(&g_ScreenRect), g_ScreenCentre[1]);
    GsSetClip(&g_ScreenRect);
    DrawOTag((u_long *)(g_DrawTable[0]->org + 0xF));
    Speech_Update();
    SoundQueue_Play();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_DrawFrame);
#endif
#undef VIEW_SHIFT
