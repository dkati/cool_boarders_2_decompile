extern void Hud_DrawStartSign();
extern void Hud_DrawReplaySign();
extern void Hud_DrawCheckpoint();
extern void Hud_DrawEndMenu();
extern void Hud_DrawMatchPanel();
extern void Hud_DrawTimeLeft();
extern void Hud_DrawRaceBar();
extern s32 g_MatchRule;
extern u8 *g_Riders[RIDERS];
extern s32 g_RaceStage; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking replay sign */
void Hud_DrawSigns(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);
    u8 *r0 = g_Riders[0], *r1 = g_Riders[1];
    s16 a = *(s16 *)(r0 + 0x3C), b = *(s16 *)(r1 + 0x3C);
    s32 t0 = *(s32 *)(r0 + 0x808), t1 = *(s32 *)(r1 + 0x808);

    Hud_DrawStartSign(w, r + RIDER_START_SIGN, hold);
    Hud_DrawMatchPanel(w, r + RIDER_RESULT_SIGN, hold, &g_MatchRule);
    Hud_DrawCheckpoint(w, 1, r + RIDER_CHECKPOINT_SIGN, hold, 0);
    Hud_DrawEndMenu(w, r + RIDER_END_SIGN, hold);
    if (mode != 3) {
        if (*(s32 *)(r + RIDER_TIME_LEFT) >= 0) {
            Hud_DrawTimeLeft(w, t1 < t0 ? t1 : t0, 0, 0);
        }
        Hud_DrawRaceBar(w, a, b, *(s16 *)(*(u8 **)(r + RIDER_START) + 0x5C));
        return;
    }
    if (g_RaceStage >= 6 && g_RaceStage < 8) {
        Hud_DrawReplaySign(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawSigns);
#endif
