extern ShTile sd_comb_800A4A50;
extern ShPrim3 sd_comb_800A4A6C;
extern void s_comb_80096D78();

/* Draw the full-screen tile at brightness v (nothing if 0) */
void s_comb_8005BB00(ShWidget *w, u8 v) {
    if (v) {
        sd_comb_800A4A50.r = v;
        sd_comb_800A4A50.g = v;
        sd_comb_800A4A50.b = v;
        *(ShTile *)D_80058ACC = sd_comb_800A4A50;
        addPrim(w->unk4 + 0xC, D_80058ACC);
        D_80058ACC += 4;
        s_comb_80096D78(w->unk4 + 0xC, &sd_comb_800A4A6C);
    }
}
