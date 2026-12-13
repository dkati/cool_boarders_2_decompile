extern s32 g_GoalTimes[];

#ifdef NON_MATCHING
/* The points of a whole run: base = of its tricks, sub = its time, n = falls */
s32 Race_TotalPoints(s32 i, s32 base, s32 sub, s32 n) {
    s32 t = base + 2500 + (g_GoalTimes[i] - sub) / 20;
    s32 v;

    if (n != 0) {
        v = t - n * 10;
    } else {
        v = t + 500;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_TotalPoints);
#endif
