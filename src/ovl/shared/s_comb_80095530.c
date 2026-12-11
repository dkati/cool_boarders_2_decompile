#ifdef NON_MATCHING
/* Length of (x, y) */
s32 s_comb_80095530(s16 x, s16 y) {
    s32 ax = x;
    s32 ay = y;

    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    return SquareRoot0(ax * ax + ay * ay);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80095530);
#endif
