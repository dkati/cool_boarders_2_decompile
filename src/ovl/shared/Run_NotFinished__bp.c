/* for: bp free hp tm */
#ifdef OVL_TM
extern s32 Park_GetMade();
extern s32 Park_GetMissed();
extern s32 Park_GetGrade();
extern s32 Park_Finish();
#else
extern s32 RetiredMenu_Run();
#endif

#ifdef NON_MATCHING
/* The run was not finished: show the menu; 1 = again, 2 = the first
   choice, 0 = leave */
#ifdef OVL_TM
s32 Run_NotFinished(s32 time) {
#else
s32 Run_NotFinished(u8 *r) {
#endif
    s32 v;

#if defined(OVL_TM)
    s32 a = Park_GetGrade();
    s32 b = Park_GetMade();

    v = Park_Finish(a, b, Park_GetMissed(), time);
    return v == 2 ? 1 : v == 0 ? 2 : 0;
#else
#if defined(OVL_BP)
    v = RetiredMenu_Run(*(s16 *)(r + RIDER_PLACE));
#else
    *(s16 *)(r + RIDER_FINISH) = *(s32 *)(r + RIDER_TIME);
#ifdef OVL_FREE
    v = RetiredMenu_Run(0);
#else
    v = RetiredMenu_Run(r); /* HP's does not use it */
#endif
#endif
    return v == 1 ? 1 : v == 0 ? 2 : 0;
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Run_NotFinished);
#endif
