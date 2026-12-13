extern s32 BigText_DrawLetters();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Text s at column col / row row with the current colour entry */
void BigText_DrawInGrid(DrawTable *w, char *s, s32 col, s32 row, s32 a4) {
    u8 *ot = (u8 *)(w->org + 3);
    ShFont *c = &g_Fonts[g_BigTextFont];
    s16 dx = c->stepX;
    s16 dy = c->stepY;
    s32 x;
    s32 y;

    if (col < 0) {
        x = -strlen(s) * c->charW;
    } else {
        x = col * c->charW - (g_ScreenWidth >> 1);
    }
    y = 0;
    if (row >= 0) {
        y = row * c->charH - (g_ScreenHeight >> 1);
    }
    BigText_DrawLetters(ot, c, s, x, y, dx, dy, a4);
    Draw_AddMode(ot, &c->prim);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigText_DrawInGrid);
#endif
