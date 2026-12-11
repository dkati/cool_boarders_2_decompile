extern u32 *s_comb_8008D91C();

#ifdef NON_MATCHING
void s_comb_8006BC40(ShWidget *w, s32 a1, s32 a2, s32 a3) {
    D_80058ACC = s_comb_8008D91C(w->unk4, D_80058ACC, a3, a1, a2, sd_comb_800A5D5C->unk18 != 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006BC40);
#endif
