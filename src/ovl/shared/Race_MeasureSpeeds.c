/* for: comb free sbc2 vs */
extern s32 Rider_DrawSpeed();
#if defined(PORT) && !defined(OVL_VS)
extern void port_hud_wide(void *from, void *to); /* port/gpu.c: the panels to the edges of the wide picture */
#endif

#ifdef NON_MATCHING
/* How far each rider moved; in a race (mode 2, a1 = -1) his speed is shown in his view */
void Race_MeasureSpeeds(s32 mode, s32 a1) {
    Rider *p;
    s32 v;
    s32 i;
    s32 view = 0, x = 0, y = 0;

    for (i = 0; i < RIDERS; i++) {
        p = g_Riders[i];
        v = 0;
#ifdef OVL_VS
        view = i;
        x = g_SplitKind != 1 ? 0x58 : i == 0 ? 0x18 : 8;
        y = g_SplitKind != 1 ? -0x38 : 0;
#endif
        if (i < VIEWS && mode == 2) {
            v = a1 & -(p->camera->view != 3);
        }
#if defined(PORT) && !defined(OVL_VS)
        u32 *hud = g_NextPrim;
        p->moved = Rider_DrawSpeed(g_ViewTables[view], p, v, x, y);
        port_hud_wide(hud, g_NextPrim);
#else
        p->moved = Rider_DrawSpeed(g_ViewTables[view], p, v, x, y);
#endif
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_MeasureSpeeds);
#endif
