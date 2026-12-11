extern s32 sd_comb_8009A39C[];

#ifdef NON_MATCHING
s32 s_comb_8005FC1C(s32 i, s32 base, s32 sub, s32 n) {
    s32 t = base + 2500 + (sd_comb_8009A39C[i] - sub) / 20;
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
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005FC1C);
#endif
