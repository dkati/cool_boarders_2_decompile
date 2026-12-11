extern u32 *s_comb_8007D780();

void s_comb_8006BBB4(ShWidget *w, s32 a1, s32 a2, s32 a3, s32 a4) {
    D_80058ACC = s_comb_8007D780(w->unk4 + 0xC, D_80058ACC, a1, a2, a3, a4);
}
