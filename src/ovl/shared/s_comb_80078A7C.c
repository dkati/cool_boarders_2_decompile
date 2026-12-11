extern void s_comb_80078BFC();

#ifdef NON_MATCHING
/* Like s_comb_80095D20, with characters at double size */
s32 s_comb_80078A7C(u32 *ot, ShColor *c, u8 *s, s32 x, s32 y, s32 dx, s32 dy, s32 wrap) {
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
        s_comb_80078BFC(ot, c);
        c->u = u;
        c->v = v;
        c->x += dx * 2;
        if (wrap && c->x >= D_80058E10 >> 1) {
            c->x = x;
            c->y += dy * 2;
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
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80078A7C);
#endif
