/* for: comb free omt sbc1 */
extern s32 g_TextFont;
extern S8006A8A8 sd_comb_800A4B50;
extern void Hud_DrawClock(u8 *w, s16 x, s32 y, s32 t);
extern void Text_DrawTime(ShWidget *w, s32 x, s32 y, s32 ms);
extern void Hud_DrawPoints(ShWidget *w, s32 x, s32 y, s32 val, s32 mode);
extern void Hud_DrawBest(ShWidget *w, s32 x, s32 y, s32 a3, s32 a4, s32 a5);
extern void Hud_DrawBestLabels(ShWidget *w, s32 kind);
extern s32 *g_BestSplits;   /* best split times */
extern void Hud_DrawScoreLabels();

#ifdef NON_MATCHING
/* The score panel: at = start and split times, n = splits passed, tr = the
   tricks so far. kind 2 to 4: the value v, the trick total, or the run's
   total so far; 1 and 5: no numbers; -1: nothing; others: time and laps. */
void Hud_DrawScore(ShWidget *w, s32 *at, s32 n, u8 *tr, s32 tricks, s32 x, s32 y, s32 kind, s32 v) {
    s32 laps = n < 4 ? n : 3;
    s32 sum = 0, row = -0x47, i;

#ifdef OVL_COMB
    if (kind >= 2 && kind <= 4) {
        Hud_DrawClock((u8 *)w, x - 0x76, y - 0x54, at[laps] - at[0]);
        for (i = 0; i < 3; i++, row += 9) {
            if (i >= laps && n < 4) {
                Text_Draw((u32 *)(w->unk4 + 0xC), g_TextFont, (u8 *)&sd_comb_800A4B50, -0x7C, row, 0);
            } else {
                Text_DrawTime(w, -0x7C, row, at[i + 1] - at[i]);
            }
        }
    }
#endif
    switch (kind) {
    case -1:
    case 1:
        break;
    case 5:
        break;
    case 2:
    case 3:
    case 4:
        if (kind == 2) {
            sum = v;
        } else {
            for (i = 0; i < tricks; i++) {
                sum += *(s32 *)(tr + i * TRICK_SIZE + TRICK_TOTAL);
            }
            if (kind == 4) {
                sum = Race_TotalPoints(g_Race->course, sum, at[laps] - at[0], v);
            }
        }
        Hud_DrawPoints(w, x - 0xA0, y - 0x1F, sum, -1);
        Hud_DrawScoreLabels(w, x - 0x98, y - 0x2C, kind);
        break;
    default:
        Hud_DrawClock((u8 *)w, x - 0x76, y - 0x54, at[laps] - at[0]);
        for (i = 0; i < 3; i++, row += 9) {
            if (i >= laps && n < 4) {
                Text_Draw((u32 *)(w->unk4 + 0xC), g_TextFont, (u8 *)&sd_comb_800A4B50, -0x7C, row, 0);
            } else {
                Text_DrawTime(w, -0x7C, row, at[i + 1] - at[i]);
            }
        }
        for (i = 0; i < tricks; i++) {
            sum += *(s32 *)(tr + i * TRICK_SIZE + TRICK_TOTAL);
        }
        Hud_DrawPoints(w, -0x98, -0x1F, sum, 0);
        Hud_DrawScoreLabels(w, -0x98, -0x1F, kind);
        break;
    }
#ifndef OVL_COMB
    if (kind != -1) {
        laps = laps - 1 < 0 ? 0 : laps - 1;
        Hud_DrawBest(w, 0x4C, -0x53, g_BestSplits[3], g_BestSplits[laps], g_BestSplits[12]);
        Hud_DrawBestLabels(w, n);
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawScore);
#endif
