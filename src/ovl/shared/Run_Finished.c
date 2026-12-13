extern s32 g_MatchRule;
extern s32 g_MatchWinner;
extern s32 MatchPanel_Menu();

#ifdef NON_MATCHING
/* Both riders are through: the panel of the match and its menu; 1 = again,
   2 = the first choice, 0 = leave */
s32 Run_Finished(void) {
    s32 r;
    s32 *q = &g_MatchRule;
    s32 f = g_Race->mode != 3;

    if (*(s16 *)(g_Riders[0] + 0x491C) == *(s16 *)(g_Riders[1] + 0x491C)) {
        g_MatchWinner = -1;
    }
    r = MatchPanel_Menu(g_Race->course, q, f);
    g_Race->rule = *q;
    if (r != 1) {
        if (r < 2) {
            if (r == 0) {
                r = 2;
            } else {
                r = 0;
            }
        } else {
            r = 0;
        }
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Run_Finished);
#endif
