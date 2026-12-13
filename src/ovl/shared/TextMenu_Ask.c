extern s16 g_MenuBarFadingIn;
extern u16 g_MenuBarLevel;
extern s32 g_MenuBarOnYes; /* left edge of the bar: 0 = No, else Yes */
extern char g_YesNoText[]; /* "Yes  No " */
extern void Text_DrawInGrid();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Ask `question` with "Yes  No" under it and a fading bar on the choice
   (left / right moves it). Returns -1 for yes, 0 for no, 1 while asking.
   An empty question resets the choice to No. */
s32 TextMenu_Ask(ShWidget *w, char *question, s32 col, s32 row, s32 keys, s32 prev) {
    s32 ret = 1;
    s32 half, hit;
    ShFont *c;
    TILE *t;
    DR_MODE mode;

    Font_SetColorMode(g_BigTextFont, 0, 0x54, 0x54, 0x70);
    if (*question == 0) {
        g_MenuBarOnYes = 0;
    }
    Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, question, col, row, 0);
    c = &g_Fonts[g_BigTextFont];
    half = (s32)strlen(g_YesNoText) * c->unk10 / 2;
    row++;
    Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, g_YesNoText, -1, row, 0);
    hit = (keys ^ prev) & keys;
    if (hit & 0x840) {
        ret = -(g_MenuBarOnYes != 0);
    }
    if (ret == 1) {
        if (hit & 0x8000) {
            g_MenuBarOnYes = -half;
        }
        if (hit & 0x2000) {
            g_MenuBarOnYes = 0;
        }
    }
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
    t = (TILE *)g_NextPrim;
    setlen(t, 3);
    setcode(t, 0x62);
    t->r0 = t->g0 = t->b0 = g_MenuBarLevel;
    t->x0 = g_MenuBarOnYes;
    t->y0 = row * c->unk12 - (g_ScreenHeight >> 1);
    t->w = half;
    t->h = c->unk12;
    addPrim(w->unk4, t);
    g_NextPrim = (u32 *)(t + 1);
    SetDrawMode(&mode, 0, 0, GetTPage(0, 1, 0, 0), 0);
    Draw_AddMode(w->unk4, &mode);
    return ret;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TextMenu_Ask);
#endif
