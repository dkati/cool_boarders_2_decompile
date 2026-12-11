extern void s_comb_80096CF4();

#ifdef NON_MATCHING
/* Draw text s one character at a time from (x, y), stepping (dx, dy);
   with wrap, go to the next line at the right edge. Returns the length. */
s32 s_comb_80095D20(u32 *ot, ShColor *c, u8 *s, s16 x, s32 y, s32 dx, s32 dy, s32 wrap) {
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
        s_comb_80096CF4(ot, c);
        c->u = u;
        c->v = v;
        c->x += dx;
        if (wrap && c->x >= D_80058E10 >> 1) {
            c->x = x;
            c->y += dy;
            if (c->y >= D_80058E18 >> 1) {
                c->y = -(D_80058E18 >> 1);
            }
        }
        s++;
        n++;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80095D20);
#endif
