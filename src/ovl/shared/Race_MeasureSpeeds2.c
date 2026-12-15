extern s32 Rider_DrawSpeed();
#if defined(PORT) && !defined(OVL_VS)
extern void port_hud_wide(void *from, void *to); /* port/gpu.c: the panels to the edges of the wide picture */
#endif

#ifdef NON_MATCHING
void Race_MeasureSpeeds2(s32 mode, s32 a1) {
    Rider *p;
    s32 v;
    s32 i;
    s32 z = 0;
    DrawTable **ot = g_DrawTable;

    for (i = 0; i < 1; i++) {
        p = g_Riders[i];
        v = 0;
        if (i == 0 && mode == 2) {
            v = a1 & -(p->camera->view != 3);
        }
#if defined(PORT) && !defined(OVL_VS)
        u32 *hud = g_NextPrim;
        p->moved = Rider_DrawSpeed(*ot, p, v, z, z);
        port_hud_wide(hud, g_NextPrim);
#else
        p->moved = Rider_DrawSpeed(*ot, p, v, z, z);
#endif
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_MeasureSpeeds2);
#endif
