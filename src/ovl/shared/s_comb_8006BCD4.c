extern void s_comb_80077548();
extern void s_comb_8007623C();

void s_comb_8006BCD4(ShWidget *w, s32 a1, s32 a2, s32 x, s32 y) {
    s_comb_80077548(w->unk4 + 0xC, a1, a2, x - 0x84, y + 0x50);
    s_comb_8007623C(w, x, y);
}
