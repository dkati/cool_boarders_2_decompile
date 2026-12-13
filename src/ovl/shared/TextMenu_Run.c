extern s32 g_TextMenuLine; /* the chosen line */
extern char g_MenuPointerText[]; /* ">" */
extern s16 g_MenuBarFadingIn;
extern u16 g_MenuBarLevel;
extern void SoundQueue_AddEffect();
extern void Text_DrawInGrid();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* A text menu of n lines (NULL = not offered), from (col, row) on. Up and
   down move the choice; returns the line taken with the cross button, -2
   for back, else -1. The choice is green with a ">" before it, or with a
   fading bar if the menu is centred (col < 0). w = NULL: no drawing, no
   sound. */
s32 TextMenu_Run(ShWidget *w, char **lines, s32 n, s32 col, s32 row, s32 keys, s32 prev) {
    ShFont *c = &g_Fonts[g_BigTextFont];
    s16 barw = c->unk10 << 5;
    s32 hit = (keys ^ prev) & keys;
    s32 ret, i;
    TILE *t;
    DR_MODE mode;

    n = (s16)n;
    col = (s16)col;
    row = (s16)row;
    if (lines[g_TextMenuLine] == NULL) {
        for (i = 0; i < n && lines[i] == NULL; i++) {
        }
        g_TextMenuLine = i;
    }
    if (hit & 0x40) {
        ret = g_TextMenuLine;
        if (w != NULL) {
            SoundQueue_AddEffect(0x12, 0x80);
        }
    } else if (hit & 0x8B0) {
        ret = -2;
    } else {
        ret = -1;
        if (hit & 0x1000) {
            if (w != NULL) {
                SoundQueue_AddEffect(0x11, 0x80);
            }
            do {
                if (--g_TextMenuLine < 0) {
                    g_TextMenuLine = n - 1;
                }
            } while (lines[g_TextMenuLine] == NULL);
        }
        if (hit & 0x4000) {
            if (w != NULL) {
                SoundQueue_AddEffect(0x11, 0x80);
            }
            do {
                if (++g_TextMenuLine == n) {
                    g_TextMenuLine = 0;
                }
            } while (lines[g_TextMenuLine] == NULL);
        }
    }
    if (lines[g_TextMenuLine] == NULL) {
        for (i = 0; i < n && lines[i] == NULL; i++) {
        }
        g_TextMenuLine = i;
    }
    if (w == NULL) {
        return ret;
    }
    Font_SetColorMode(g_BigTextFont, 0, 0x80, 0x80, 0x80);
    for (i = 0; i < n; i++) {
        if (lines[i] == NULL) {
            continue;
        }
        if (i == g_TextMenuLine) {
            Font_SetColorMode(g_BigTextFont, 0, 0, 0xFF, 0);
            Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, lines[i], col, row, 0);
            if (col < 0) {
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
                t->x0 = -barw / 2;
                t->y0 = row * c->unk12 - (g_ScreenHeight >> 1);
                t->w = barw;
                t->h = c->unk12;
                addPrim(w->unk4, t);
                g_NextPrim = (u32 *)(t + 1);
                SetDrawMode(&mode, 0, 0, GetTPage(0, 1, 0, 0), 0);
                Draw_AddMode(w->unk4, &mode);
            } else {
                Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, g_MenuPointerText, col - 2, row, 0);
            }
            Font_SetColorMode(g_BigTextFont, 0, 0x80, 0x80, 0x80);
        } else {
            Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, lines[i], col, row, 0);
        }
        row++;
    }
    return ret;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TextMenu_Run);
#endif
