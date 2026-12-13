extern s16 sd_comb_8009A908; /* fading in */
extern u16 sd_comb_8009A90A; /* level */
extern s32 sd_comb_8009A90C; /* left edge of the bar: 0 = No, else Yes */
extern char sd_comb_800991E8[]; /* "Yes  No " */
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
        sd_comb_8009A90C = 0;
    }
    Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, question, col, row, 0);
    c = &g_Fonts[g_BigTextFont];
    half = (s32)strlen(sd_comb_800991E8) * c->unk10 / 2;
    row++;
    Text_DrawInGrid(w->unk4 + 0xC, g_BigTextFont, sd_comb_800991E8, -1, row, 0);
    hit = (keys ^ prev) & keys;
    if (hit & 0x840) {
        ret = -(sd_comb_8009A90C != 0);
    }
    if (ret == 1) {
        if (hit & 0x8000) {
            sd_comb_8009A90C = -half;
        }
        if (hit & 0x2000) {
            sd_comb_8009A90C = 0;
        }
    }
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
    t->x0 = sd_comb_8009A90C;
    t->y0 = row * c->unk12 - (D_80058E18 >> 1);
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
