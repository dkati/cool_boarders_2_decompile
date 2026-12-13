extern ShTile g_LateFadeTile;
extern ShPrim3 g_LateFadeMode;
extern void Draw_AddMode();

/* Draw the full-screen tile at brightness v (nothing if 0) */
void Screen_FadeLate(DrawTable *w, u8 v) {
    if (v) {
        g_LateFadeTile.r = v;
        g_LateFadeTile.g = v;
        g_LateFadeTile.b = v;
        *(ShTile *)g_NextPrim = g_LateFadeTile;
        addPrim(w->org + 3, g_NextPrim);
        g_NextPrim += 4;
        Draw_AddMode(w->org + 3, &g_LateFadeMode);
    }
}
