extern void Hud_DrawStartSign();
extern void Hud_DrawReplaySign();
extern void TrickPanel_Update(ShWidget *w, s16 frame, s32 flip, s32 spin, s32 on);
extern void Combo_Update(ShWidget *w, u8 *r, s16 hold);
extern s32 sd_comb_8009FF9C;
extern s32 g_RaceStage; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking replay sign */
void Hud_DrawSigns(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);

    Hud_DrawStartSign(w, r + RIDER_START_SIGN, hold);
    if (mode != 3) {
        TrickPanel_Update(w, *(s16 *)(r + 0x3C), *(s32 *)(r + RIDER_SPIN), *(s32 *)(r + RIDER_FLIP), sd_comb_8009FF9C);
        Combo_Update(w, r, hold);
        return;
    }
    if (g_RaceStage >= 6 && g_RaceStage < 8) {
        Hud_DrawReplaySign(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawSigns);
#endif
