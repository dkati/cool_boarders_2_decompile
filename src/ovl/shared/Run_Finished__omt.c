/* for: free hp omt */
#define W(o) (*(s32 *)(r + (o)))
#ifdef OVL_HP
#define TRICKS 0x31
extern s32 Judges_TotalMarks();
#else
#define TRICKS 6
#endif
extern s32 g_GoalTimes[]; /* time to beat per course */
extern s32 Trick_GetName(u8 *t, char *s, s32 part);
#ifdef OVL_FREE
extern s32 Run_EnterRecords(s32 who, u8 board, u8 kind, s32 v0, s32 v1, s32 v2, u32 *times, u32 total,
                           u8 *name0, u8 *name1);
#else
extern s32 Run_EnterRecords();
#endif

#ifdef NON_MATCHING
/* End of a finished run: add up the trick scores and find the best trick
   and its name, put the run into the records and show the menu after it;
   1 = again, 2 = the first choice, 0 = leave. Only FREE passes the total
   and the split times on. */
s32 Run_Finished(u8 *r) {
    u8 *trick = *(u8 **)(r + RIDER_TRICK_LIST);
    char name[2][0x40];
    s32 split[3];
    u32 best = 0, sum = 0;
    s32 which = 0;
    s32 time = W(RIDER_SPLITS + 0xC);
    s32 total, i, v;

    for (i = 0; i < TRICKS; i++) {
        u32 pts = *(u32 *)(trick + i * TRICK_SIZE + TRICK_TOTAL);

        sum += pts;
        if (best < pts) {
            which = i;
            best = pts;
        }
    }
    for (i = 0; i < 2; i++) {
        Trick_GetName(trick + which * TRICK_SIZE, name[i], i);
    }
    total = sum + 2500 + (g_GoalTimes[g_Race->course] - time) / 20;
    if (*(s16 *)(r + RIDER_FALLS) != 0) {
        total -= *(s16 *)(r + RIDER_FALLS) * 10; /* falls */
    } else {
        total += 500;
    }
    for (i = 0; i < 3; i++) {
        split[i] = W(RIDER_SPLITS + 0x4 + i * 4) - W(RIDER_SPLITS + i * 4);
    }
#if defined(OVL_FREE)
    if (total < 0) {
        total = 0;
    }
    v = Run_EnterRecords(g_Race->course, g_Race->rider, g_Race->board, time, sum, total,
                        (u32 *)split, best, (u8 *)name[0], (u8 *)name[1]);
#elif defined(OVL_HP)
    v = Run_EnterRecords(g_Race->rider, g_Race->board, Judges_TotalMarks(), best, name[0], name[1]);
#else
    v = Run_EnterRecords(g_Race->course, g_Race->rider, g_Race->board, best, name[0],
                        name[1]);
#endif
    return v >= 3 || v < 0 ? 0 : v == 0 ? 2 : 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Run_Finished);
#endif
#undef W
#undef TRICKS
