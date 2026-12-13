/* for: main_sel */
typedef struct { s16 y[16]; } S8005D8C4_T;
extern S8005D8C4_T g_ShakeSteps;
extern s16 g_ShakeFrame;
extern s16 g_GsDispEnvScreenY;         /* GsDISPENV.screen.y */

#ifdef NON_MATCHING
/* Shake the screen: one step of the table per frame. Returns 1 on the last. */
s32 RaceMenu_ShakeScreen(void) {
    S8005D8C4_T t = g_ShakeSteps;

    if (g_ShakeFrame == 15) {
        g_ShakeFrame = 0;
    }
    g_GsDispEnvScreenY = t.y[g_ShakeFrame++];
    return g_ShakeFrame == 15;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceMenu_ShakeScreen);
#endif
