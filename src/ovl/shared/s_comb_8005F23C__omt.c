extern void s_comb_8006BB20();
extern void s_comb_8006AB94();
extern s32 g_RaceStage; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking sign */
void s_comb_8005F23C(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);

    s_comb_8006BB20(w, r + RIDER_START_SIGN, hold);
    if (mode == 3 && g_RaceStage >= 6 && g_RaceStage < 8) {
        s_comb_8006AB94(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005F23C);
#endif
