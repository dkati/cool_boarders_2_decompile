extern u32 *s_comb_8008EBB0();

void s_comb_8006BC04(ShWidget *w, s32 a1, s32 a2) {
    D_80058ACC = s_comb_8008EBB0(w->unk4, D_80058ACC, a1, a2);
}
