extern s32 g_RaceClock;

/* Stop the counter g_RaceClock at 0 if it is not running */
void RaceClock_Start(void) {
    if (g_RaceClock < 0) {
        g_RaceClock = 0;
    }
}
