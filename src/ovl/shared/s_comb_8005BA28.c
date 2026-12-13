extern ShTile sd_comb_800A4A40;
extern ShPrim3 sd_comb_800A4A60;
extern void s_comb_80096D78();

/* Draw the full-screen tile at brightness v (nothing if 0) */
void s_comb_8005BA28(ShWidget *w, u8 v) {
    if (v) {
        sd_comb_800A4A40.r = v;
        sd_comb_800A4A40.g = v;
        sd_comb_800A4A40.b = v;
        *(ShTile *)g_NextPrim = sd_comb_800A4A40;
        addPrim(w->unk4 + 0xC, g_NextPrim);
        g_NextPrim += 4;
        s_comb_80096D78(w->unk4 + 0xC, &sd_comb_800A4A60);
    }
}
