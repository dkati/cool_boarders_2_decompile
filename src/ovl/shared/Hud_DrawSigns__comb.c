/* for: comb vs */
extern void Hud_DrawStartSign();
extern void Hud_DrawReplaySign();
extern void Hud_DrawCheckpoint();
extern void Hud_DrawEndMenu();
extern void Hud_DrawMatchPanel();
extern void Hud_DrawTimeLeft();
extern void Hud_DrawRaceBar();
extern s32 g_MatchRule;
extern Rider *g_Riders[RIDERS];
extern s32 g_RaceStage; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking replay sign */
void Hud_DrawSigns(DrawTable *w, Rider *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);
    Rider *r0 = g_Riders[0], *r1 = g_Riders[1];
    s16 a = r0->now.piece, b = r1->now.piece;
    s32 t0 = r0->timeLeft, t1 = r1->timeLeft;

    Hud_DrawStartSign(w, &r->startSign, hold);
    Hud_DrawMatchPanel(w, &r->resultSign, hold, &g_MatchRule);
    Hud_DrawCheckpoint(w, 1, &r->checkpointSign, hold, 0);
    Hud_DrawEndMenu(w, &r->endSign, hold);
    if (mode != 3) {
        if (r->timeLeft >= 0) {
#ifdef OVL_VS
            Hud_DrawTimeLeft(w, t1 < t0 ? t1 : t0, g_SplitKind == 2 ? 0x78 : 0, g_SplitKind == 2 ? 0x5C : 0);
#else
            Hud_DrawTimeLeft(w, t1 < t0 ? t1 : t0, 0, 0);
#endif
        }
#ifdef OVL_VS
        Hud_DrawRaceBar(w, a, b, r->start->end, g_SplitKind);
#else
        Hud_DrawRaceBar(w, a, b, r->start->end);
#endif
        return;
    }
    if (g_RaceStage >= 6 && g_RaceStage < 8) {
        Hud_DrawReplaySign(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawSigns);
#endif
