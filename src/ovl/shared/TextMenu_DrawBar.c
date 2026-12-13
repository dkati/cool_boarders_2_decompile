extern s16 g_MenuBarFadingIn;
extern u16 g_MenuBarLevel;
extern void Draw_AddMode();

/* A pulsing semi-transparent rectangle */
void TextMenu_DrawBar(ShWidget *w, s16 x, s16 y, s16 ww, u16 h) {
    ShTile t;
    DR_MODE dm;

    if (g_MenuBarFadingIn != 0) {
        g_MenuBarLevel += 10;
        if ((s16)g_MenuBarLevel >= 0x100) {
            g_MenuBarLevel = 0xFF;
            g_MenuBarFadingIn = 0;
        }
    } else {
        g_MenuBarLevel -= 10;
        if ((s16)g_MenuBarLevel < 0) {
            g_MenuBarLevel = 0;
            g_MenuBarFadingIn = -1;
        }
    }
    t.h = h;
    setTile(&t);
    t.y = y;
    t.x = x;
    t.w = ww;
    setSemiTrans(&t, 1);
    t.r = g_MenuBarLevel;
    t.g = g_MenuBarLevel;
    t.b = g_MenuBarLevel;
    *(ShTile *)g_NextPrim = t;
    addPrim((u32 *)w->unk4, g_NextPrim);
    g_NextPrim += 4;
    SetDrawMode(&dm, 0, 0, GetTPage(0, 1, 0, 0), 0);
    Draw_AddMode(w->unk4, &dm);
}
