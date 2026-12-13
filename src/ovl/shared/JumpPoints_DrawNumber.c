#ifdef NON_MATCHING
/* Draw a number in the big digits, right to left from x, with its unit
   picture after it. Nothing is drawn left of `min`. */
u32 *JumpPoints_DrawNumber(u32 *ot, u32 *prim, s32 x, s32 y, s32 val, s32 min) {
    SPRT *p = (SPRT *)prim;
    s32 cx;

    x = (s16)x;
    if (x >= min) {
        cx = x;
        do {
            setSprt(p);
            p->x0 = cx;
            p->y0 = y;
            p->w = 0xC;
            p->h = 0x10;
            p->u0 = val % 10 * 0xC + 0x80;
            p->v0 = 0xB0;
            p->clut = 0x7332;
            p->r0 = p->g0 = p->b0 = 0x80;
            addPrim(ot, p);
            p++;
            val /= 10;
            cx -= 0xC;
        } while (val > 0 && cx >= min);
    }
    if (x + 0xC < min) {
        return (u32 *)p;
    }
    setSprt(p);
    p->x0 = x + 0xC;
    p->y0 = y;
    p->w = 0x18;
    p->h = 0x10;
    p->u0 = 0x90;
    p->v0 = 0x2C;
    p->clut = 0x7332;
    p->r0 = p->g0 = p->b0 = 0x80;
    addPrim(ot, p);
    p++;
    setlen(p, 1);
    ((DR_TPAGE *)p)->code[0] = GetGraphType() == 1 || GetGraphType() == 2 ? 0xE1000816 : 0xE1000216;
    addPrim(ot, p);
    return (u32 *)p + 2;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, JumpPoints_DrawNumber);
#endif
