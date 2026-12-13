extern s32 g_MatchRule;
extern s32 MatchPanel_Menu();

#ifdef NON_MATCHING
/* The same after a run that was not finished */
s32 Run_GivenUp(Rider *p) {
    s32 r;
    s32 *q = &g_MatchRule;
    s32 f = g_Race->mode != 3;

    p->record.finish = p->time;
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
INCLUDE_ASM(OVL_ASM_DIR, Run_GivenUp);
#endif
