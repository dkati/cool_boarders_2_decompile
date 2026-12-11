extern s16 sd_comb_8009A908; /* fading in */
extern u16 sd_comb_8009A90A; /* level */
extern void s_comb_80096D78();

/* A pulsing semi-transparent rectangle */
void s_comb_80074240(ShWidget *w, s16 x, s16 y, s16 ww, u16 h) {
    ShTile t;
    DR_MODE dm;

    if (sd_comb_8009A908 != 0) {
        sd_comb_8009A90A += 10;
        if ((s16)sd_comb_8009A90A >= 0x100) {
            sd_comb_8009A90A = 0xFF;
            sd_comb_8009A908 = 0;
        }
    } else {
        sd_comb_8009A90A -= 10;
        if ((s16)sd_comb_8009A90A < 0) {
            sd_comb_8009A90A = 0;
            sd_comb_8009A908 = -1;
        }
    }
    t.h = h;
    setTile(&t);
    t.y = y;
    t.x = x;
    t.w = ww;
    setSemiTrans(&t, 1);
    t.r = sd_comb_8009A90A;
    t.g = sd_comb_8009A90A;
    t.b = sd_comb_8009A90A;
    *(ShTile *)D_80058ACC = t;
    addPrim((u32 *)w->unk4, D_80058ACC);
    D_80058ACC += 4;
    SetDrawMode(&dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
    s_comb_80096D78(w->unk4, &dm);
}
