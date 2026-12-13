#define H(r, o) (*(s16 *)((r) + (o)))
#define W(r, o) (*(s32 *)((r) + (o)))
extern s32 g_ScoreKind;

#ifdef NON_MATCHING
/* In a two-rider race at the finish (state 3 or 4), work out the place
   (1 or 2) of rider p from the two riders' totals (state 4: final score) */
s16 Race_FinalPlace(u8 *p) {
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
    u8 *r;

    if (g_ScoreKind < 5 && g_ScoreKind >= 3) {
        for (i = 0; i < 2; i++) {
            r = g_Riders[i];
            k = H(r, RIDER_CHECKPOINT);
            if (k >= 4) {
                k = 3;
            }
            n = H(r, RIDER_TRICK_COUNT);
            tot[i] = 0;
            for (j = 0; j < n; j++) {
                tot[i] += W(*(u8 **)(r + RIDER_TRICK_LIST) + j * TRICK_SIZE, TRICK_TOTAL);
            }
            if (g_ScoreKind == 4) {
                sc[i] = Race_TotalPoints(course, tot[i], W(r, RIDER_SPLITS + k * 4) - W(r, RIDER_SPLITS), H(r, RIDER_FALLS));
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
        H(p, RIDER_PLACE) = v;
        H(*(u8 **)(p + RIDER_START), 0x58) = v;
    } else {
        v = H(p, RIDER_PLACE);
    }
    return v;
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_FinalPlace);
#endif
