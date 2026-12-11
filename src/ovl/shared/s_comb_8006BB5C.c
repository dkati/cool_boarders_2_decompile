extern s32 sd_comb_800A5EA8;
extern u32 *s_comb_8007CD1C();

void s_comb_8006BB5C(ShWidget *w, s32 a1, s32 a2, s32 a3, s32 a4) {
    sd_comb_800A5EA8 = a4 - 1;
    D_80058ACC = s_comb_8007CD1C(w->unk4 + 0xC, D_80058ACC, a1, a2, a3);
}
