extern void s_comb_8006BB20();
extern void s_comb_8006AB94();
extern void s_comb_8006BBB4();
extern void s_comb_8006BC04();
extern void s_comb_8006AB40();
extern void s_comb_8006C4AC();
extern u8 g_Racers[];
extern s32 g_RaceStage; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking sign */
void s_comb_8005F23C(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);

    s_comb_8006BB20(w, r + RIDER_START_SIGN, hold);
    s_comb_8006BBB4(w, 1, r + RIDER_CHECKPOINT_SIGN, hold, 0);
    s_comb_8006BC04(w, r + RIDER_END_SIGN, hold);
    if (mode != 3) {
        if (*(s32 *)(r + RIDER_TIME_LEFT) >= 0) {
            s_comb_8006AB40(w, *(s32 *)(r + RIDER_TIME_LEFT), 0, 0);
        }
        s_comb_8006C4AC(w, g_Racers);
        return;
    }
    if (g_RaceStage >= 6 && g_RaceStage < 8) {
        s_comb_8006AB94(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005F23C);
#endif
