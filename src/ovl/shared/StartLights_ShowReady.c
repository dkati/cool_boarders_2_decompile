#ifdef NON_MATCHING
/* Set the start lights to "wait". mode 0: both, 1 and 2: one of them, the
   other one shows "go" */
void StartLights_ShowReady(s16 mode) {
    RECT r;
    u32 *p;

    r.x = 0x300;
    r.y = 0x1C7;
    r.w = 16;
    r.h = 1;
    if (mode == 1) {
        p = g_StartLightGo;
    } else if (mode == 2) {
        LoadImage(&r, g_StartLightReady);
        r.x = 0x310;
        LoadImage(&r, g_StartLightReady + 16);
        return;
    } else {
        p = g_StartLightReady;
    }
    LoadImage(&r, p);
    r.x = 0x310;
    LoadImage(&r, g_StartLightReady);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, StartLights_ShowReady);
#endif
