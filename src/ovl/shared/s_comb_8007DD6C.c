#ifdef NON_MATCHING
s32 s_comb_8007DD6C(s32 y, s32 d) {
    s32 x = y;

    if (x > 74) {
        if (x < 87) {
            y = (x - 74) * 12 / 10 + 74;
        } else {
            y = x - 12;
            if (x > 96) {
                y = x - 10;
            }
        }
    }
    return ((y << 8) - y) / d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007DD6C);
#endif
