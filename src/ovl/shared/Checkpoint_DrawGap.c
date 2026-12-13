extern u8 sd_comb_80099348[4]; /* "ces": "sec" drawn right to left */

#ifdef NON_MATCHING
/* Draw a time difference in 1/1000 s like "+0.350sec", right to left from
   x + 32: "sec", the digits with a point after the third, then the sign.
   Red when it is behind (+), blue when ahead. */
u32 *Checkpoint_DrawGap(u32 *ot, u32 *prim, s32 x, s32 y, s32 val) {
    SPRT *p = (SPRT *)prim;
    s32 sign = '+' - 0x20, r = 0x80, b = 0x40;
    s32 last = 0, i, u;

    if (val < 0) {
        sign = '_' - 0x20;
        r = 0x40;
        b = 0x80;
        val = -val;
    }
    x += 0x20;
    for (i = 0; last < 2; i++) {
        if (last == 1) {
            u = sign;
            last = 2;
        } else if (i < 3) {
            u = sd_comb_80099348[i] - 0x20;
        } else if (i == 6) {
            u = '.' - 0x20;
        } else {
            u = val % 10 + '0' - 0x20;
            val /= 10;
            if (i >= 7 && val == 0) {
                last = 1;
            }
        }
        setSprt(p);
        p->w = 8;
        p->h = 0xC;
        p->x0 = x;
        p->y0 = y;
        p->u0 = (u % 16) * 8;
        p->v0 = (u / 16) * 0xC;
        p->r0 = r;
        p->g0 = 0x40;
        p->b0 = b;
        p->clut = 0x733E;
        x -= 8;
        addPrim(ot, p);
        p++;
    }
    ((DR_TPAGE *)p)->code[0] = 0xE1000015;
    setlen(p, 1);
    addPrim(ot, p);
    return (u32 *)p + 2;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Checkpoint_DrawGap);
#endif
