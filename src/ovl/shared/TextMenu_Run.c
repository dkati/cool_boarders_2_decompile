extern s32 g_TextMenuLine; /* the chosen line */
extern char sd_comb_800991F4[]; /* ">" */
extern s16 sd_comb_8009A908; /* fading in */
extern u16 sd_comb_8009A90A; /* level */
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
                t = (TILE *)g_NextPrim;
                setlen(t, 3);
                setcode(t, 0x62);
                t->r0 = t->g0 = t->b0 = sd_comb_8009A90A;
                t->x0 = -barw / 2;
                t->y0 = row * c->unk12 - (D_80058E18 >> 1);
                t->w = barw;
                t->h = c->unk12;
                addPrim(w->unk4, t);
                g_NextPrim = (u32 *)(t + 1);
                SetDrawMode(&mode, 0, 0, GetTPage(0, 1, 0, 0), 0);
                Draw_AddMode(w->unk4, &mode);
            } else {
                Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, sd_comb_800991F4, col - 2, row, 0);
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
