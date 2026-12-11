#ifdef NON_MATCHING
/* Length of (x, y), rounded */
s32 s_comb_80095588(s16 x, s16 y) {
    s32 ax = x;
    s32 ay = y;
    u32 r;

    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    r = SquareRoot12((ay * ay + ax * ax) << 12);
    return ((r >> 11) & 1) + (r >> 12);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80095588);
#endif
