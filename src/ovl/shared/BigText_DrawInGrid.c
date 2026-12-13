extern s32 BigText_DrawLetters();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Text s at column col / row row with the current colour entry */
void BigText_DrawInGrid(ShWidget *w, char *s, s32 col, s32 row, s32 a4) {
    u8 *ot = w->unk4 + 0xC;
    ShFont *c = &g_Fonts[g_BigTextFont];
    s16 dx = c->unk20;
    s16 dy = c->unk22;
    s32 x;
    s32 y;

    if (col < 0) {
        x = -strlen(s) * c->unk10;
    } else {
        x = col * c->unk10 - (g_ScreenWidth >> 1);
    }
    y = 0;
    if (row >= 0) {
        y = row * c->unk12 - (g_ScreenHeight >> 1);
    }
    BigText_DrawLetters(ot, c, s, x, y, dx, dy, a4);
    Draw_AddMode(ot, &c->prim);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigText_DrawInGrid);
#endif
