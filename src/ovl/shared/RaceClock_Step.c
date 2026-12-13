extern s32 g_RaceClock;

/* Count g_RaceClock up while it runs (a negative value means stopped) */
void RaceClock_Step(void) {
    if (g_RaceClock >= 0) {
        g_RaceClock++;
    }
}
