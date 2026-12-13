extern void Draw_AddSprite();

#ifdef NON_MATCHING
/* Draw text s one character at a time from (x, y), stepping (dx, dy);
   with wrap, go to the next line at the right edge. Returns the length. */
s32 Text_DrawLetters(u32 *ot, ShFont *c, u8 *s, s16 x, s32 y, s32 dx, s32 dy, s32 wrap) {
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
        Draw_AddSprite(ot, c);
        c->u = u;
        c->v = v;
        c->x += dx;
        if (wrap && c->x >= g_ScreenWidth >> 1) {
            c->x = x;
            c->y += dy;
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
INCLUDE_ASM(OVL_ASM_DIR, Text_DrawLetters);
#endif
