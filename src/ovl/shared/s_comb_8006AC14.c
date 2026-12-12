extern void s_comb_8007676C();

#ifdef NON_MATCHING
/* Move v by 4 (down if dir is set), keep it within 80..160, draw at x+v, y-52 */
s32 s_comb_8006AC14(s32 arg0, s32 dir, s32 v, s32 x, s32 y) {
    if (dir != 0) {
        v -= 4;
    } else {
        v += 4;
    }
    if (v < 80) {
        v = 80;
    }
    if (v > 160) {
        v = 160;
    }
    s_comb_8007676C(arg0, v + x, y - 0x34);
    return v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006AC14);
#endif
