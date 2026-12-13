/* for: hp tm vs */
extern s32 g_TextFont;
extern S8006A8A8 sd_comb_800A4B50;
extern void Hud_DrawClock(u8 *w, s16 x, s32 y, s32 t);
extern void Text_DrawTime(ShWidget *w, s32 x, s32 y, s32 ms);
extern void Hud_DrawPoints(ShWidget *w, s32 x, s32 y, s32 val, s32 mode);
#ifdef OVL_TM
extern s32 Park_GetMade();
extern s32 Park_GetMissed();
extern void Park_DrawPanel();
extern void Park_DrawTime();
#define PANEL_PICS Hud_DrawScoreLabels
#else
#define PANEL_PICS Hud_DrawScoreLabels3
#endif
extern void PANEL_PICS();

#ifdef NON_MATCHING
/* The score panel: at = start and split times, n = splits passed, tr = the
   tricks so far. kind 2 to 4: the value v, the trick total, or the run's
   total so far; 1 and 5: no numbers; -1: nothing; others: time and laps. */
void Hud_DrawScore3(ShWidget *w, s32 *at, s32 n, u8 *tr, s32 tricks, s32 x, s32 y, s32 kind, s32 v) {
    s32 laps = n < 4 ? n : 3;
    s32 sum = 0, row = -0x47, i;

    switch (kind) {
    case -1:
    case 1:
        break;
    case 5:
#ifdef OVL_TM
        Park_DrawPanel(w, x - 0x76, y - 0x54, at[laps] - at[0], Park_GetMade(), Park_GetMissed());
        PANEL_PICS(w, x - 0x98, y - 0x54, kind);
#endif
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
        PANEL_PICS(w, x - 0x98, y - 0x2C, kind);
        break;
    default:
#ifdef OVL_TM
        Park_DrawTime(w, x - 0x76, y - 0x54, at[laps] - at[0]);
#else
        Hud_DrawClock((u8 *)w, x - 0x76, y - 0x54, at[laps] - at[0]);
#endif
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
        PANEL_PICS(w, -0x98, -0x1F, kind);
        break;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawScore3);
#endif
#undef PANEL_PICS
