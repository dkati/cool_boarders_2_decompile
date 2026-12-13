/* for: main_sel */
typedef struct { s16 y[16]; } ShakeSteps;
extern DISPENV g_GsDispEnv;
extern ShakeSteps g_ShakeSteps;
extern s16 g_ShakeFrame;

#ifdef NON_MATCHING
/* Shake the screen: one step of the table per frame. Returns 1 on the last. */
s32 RaceMenu_ShakeScreen(void) {
    ShakeSteps t = g_ShakeSteps;

    if (g_ShakeFrame == 15) {
        g_ShakeFrame = 0;
    }
    g_GsDispEnv.screen.y = t.y[g_ShakeFrame++];
    return g_ShakeFrame == 15;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceMenu_ShakeScreen);
#endif
