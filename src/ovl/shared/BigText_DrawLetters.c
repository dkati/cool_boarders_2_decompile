extern void BigText_DrawLetter();

#ifdef NON_MATCHING
/* Like Text_DrawLetters, with characters at double size */
s32 BigText_DrawLetters(u32 *ot, ShFont *c, u8 *s, s32 x, s32 y, s32 dx, s32 dy, s32 wrap) {
    s32 n = 0;
    u8 u;
    u8 v;
    u8 ch;

    c->x = x;
    c->y = y;
    while (*s != 0) {
        ch = *s;
        u = c->u;
        v = c->v;
        c->u = u + c->unk10 * (ch & 0xF);
        c->v = c->v + c->unk12 * (s16)((ch >> 4) - 2);
        BigText_DrawLetter(ot, c);
        c->u = u;
        c->v = v;
        c->x += dx * 2;
        if (wrap && c->x >= g_ScreenWidth >> 1) {
            c->x = x;
            c->y += dy * 2;
            if (c->y >= g_ScreenHeight >> 1) {
                c->y = -(g_ScreenHeight >> 1);
            }
        }
        s++;
        n++;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigText_DrawLetters);
#endif
