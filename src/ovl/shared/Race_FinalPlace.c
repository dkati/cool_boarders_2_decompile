extern s32 g_ScoreKind;

#ifdef NON_MATCHING
/* In a two-rider race at the finish (state 3 or 4), work out the place
   (1 or 2) of rider p from the two riders' totals (state 4: final score) */
s16 Race_FinalPlace(Rider *p) {
    s32 tot[2];
    s32 sc[2];
    s16 course = g_Race->course;
    s32 i;
    s32 j;
    s32 n;
    s16 k;
    s16 v;
    s16 a;
    s16 b;
    Rider *r;

    if (g_ScoreKind < 5 && g_ScoreKind >= 3) {
        for (i = 0; i < 2; i++) {
            r = g_Riders[i];
            k = r->checkpoint;
            if (k >= 4) {
                k = 3;
            }
            n = r->trickCount;
            tot[i] = 0;
            for (j = 0; j < n; j++) {
                tot[i] += *(s32 *)(((u8 *)r->tricks + j * TRICK_SIZE) + TRICK_TOTAL);
            }
            if (g_ScoreKind == 4) {
                sc[i] = Race_TotalPoints(course, tot[i], r->record.splits[k] - r->record.splits[0], r->record.falls);
            } else {
                sc[i] = tot[i];
            }
        }
        if (sc[0] == sc[1]) {
            a = 1;
            b = 1;
        } else if (sc[0] >= sc[1]) {
            a = 1;
            b = 2;
        } else {
            a = 2;
            b = 1;
        }
        v = b;
        if (p == g_Riders[0]) {
            v = a;
        }
        p->place = v;
        *(s16 *)(((u8 *)p->start) + 0x58) = v;
    } else {
        v = p->place;
    }
    return v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_FinalPlace);
#endif
