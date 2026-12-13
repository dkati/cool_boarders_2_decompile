extern ShTile g_FadeTile;
extern ShPrim3 g_FadeMode;
extern void Draw_AddMode();

/* Draw the full-screen tile at brightness v (nothing if 0) */
void Screen_Fade(ShWidget *w, u8 v) {
    if (v) {
        g_FadeTile.r = v;
        g_FadeTile.g = v;
        g_FadeTile.b = v;
        *(ShTile *)g_NextPrim = g_FadeTile;
        addPrim(w->unk4 + 0xC, g_NextPrim);
        g_NextPrim += 4;
        Draw_AddMode(w->unk4 + 0xC, &g_FadeMode);
    }
}
