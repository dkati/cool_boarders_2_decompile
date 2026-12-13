extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Text s with colour entry i at column col / row row (col < 0: centred) */
void Text_DrawInGrid(u32 *ot, s32 i, char *s, s32 col, s32 row, s32 wrap) {
    ShFont *c = &g_Fonts[i];
    s16 dx = c->unk20;
    s16 dy = c->unk22;
    s32 x;
    s32 y;

    if (col < 0) {
        x = -(strlen(s) >> 1) * c->unk10;
    } else {
        x = col * c->unk10 - (g_ScreenWidth >> 1);
    }
    y = 0;
    if (row >= 0) {
        y = row * c->unk12 - (g_ScreenHeight >> 1);
    }
    Text_DrawLetters(ot, c, (u8 *)s, x, y, dx, dy, wrap);
    Draw_AddMode(ot, &c->prim);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Text_DrawInGrid);
#endif
