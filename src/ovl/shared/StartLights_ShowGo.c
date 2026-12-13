#ifdef NON_MATCHING
/* Set the start lights to "go". mode as in StartLights_ShowReady */
void StartLights_ShowGo(s16 mode) {
    RECT r;
    u32 *p;

    r.x = 0x300;
    r.y = 0x1C7;
    r.w = 16;
    r.h = 1;
    if (mode == 1) {
        p = g_StartLightReady;
    } else if (mode == 2) {
        LoadImage(&r, g_StartLightGo);
        r.x = 0x310;
        LoadImage(&r, g_StartLightGo - 16);
        return;
    } else {
        p = g_StartLightGo;
    }
    LoadImage(&r, p);
    r.x = 0x310;
    LoadImage(&r, g_StartLightGo);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, StartLights_ShowGo);
#endif
