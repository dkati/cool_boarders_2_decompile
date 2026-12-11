#ifdef NON_MATCHING
/* Scale x (bends the curve above 61), times 255 / d */
s32 s_comb_8007DCE0(s32 y, s32 d) {
    s32 x = y;

    if (x > 61) {
        if (x < 72) {
            y = (x - 61) * 12 / 10 + 61;
        } else {
            y = x - 10;
        }
    }
    return ((y << 8) - y) / d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007DCE0);
#endif
