extern void s_comb_80077EE4();

#ifdef NON_MATCHING
void s_bp_800766E4(ShWidget *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    s_comb_80077EE4(a0, a1, a2, a3);
    s_comb_80077EE4(a0, a1, a2 + 9, a4);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_800766E4);
#endif
