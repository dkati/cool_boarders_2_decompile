extern void Hud_DrawStartSign();
extern void Hud_DrawReplaySign();
extern void Hud_DrawCheckpoint();
extern void Hud_DrawEndMenu();
extern void Hud_DrawTimeLeft();
extern void s_comb_8006C4AC();
extern u8 g_Racers[];
extern s32 g_RaceStage; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking replay sign */
void Hud_DrawSigns(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);

    Hud_DrawStartSign(w, r + RIDER_START_SIGN, hold);
    Hud_DrawCheckpoint(w, 1, r + RIDER_CHECKPOINT_SIGN, hold, 0);
    Hud_DrawEndMenu(w, r + RIDER_END_SIGN, hold);
    if (mode != 3) {
        if (*(s32 *)(r + RIDER_TIME_LEFT) >= 0) {
            Hud_DrawTimeLeft(w, *(s32 *)(r + RIDER_TIME_LEFT), 0, 0);
        }
        s_comb_8006C4AC(w, g_Racers);
        return;
    }
    if (g_RaceStage >= 6 && g_RaceStage < 8) {
        Hud_DrawReplaySign(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawSigns);
#endif
