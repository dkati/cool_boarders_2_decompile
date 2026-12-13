/* for: bp free hp tm */
#ifdef OVL_TM
extern s32 func_80074218();
extern s32 func_80074228();
extern s32 func_80074238();
extern s32 func_80088FE0();
#else
extern s32 s_comb_8008F078();
#endif

#ifdef NON_MATCHING
/* The run was not finished: show the menu; 1 = again, 2 = the first
   choice, 0 = leave */
s32 s_sbc1_8005FBB0(u8 *r) {
    s32 v;

#if defined(OVL_TM)
    s32 a = func_80074238();
    s32 b = func_80074218();

    v = func_80088FE0(a, b, func_80074228(), r);
    return v == 2 ? 1 : v == 0 ? 2 : 0;
#else
#if defined(OVL_BP)
    v = s_comb_8008F078(*(s16 *)(r + RIDER_PLACE));
#else
    *(s16 *)(r + RIDER_FINISH) = *(s32 *)(r + RIDER_TIME);
#ifdef OVL_FREE
    v = s_comb_8008F078(0);
#else
    v = s_comb_8008F078(r); /* HP's does not use it */
#endif
#endif
    return v == 1 ? 1 : v == 0 ? 2 : 0;
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_sbc1_8005FBB0);
#endif
