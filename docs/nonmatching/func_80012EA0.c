/* Near-match draft (step 61). Same instructions and frame; the saved registers differ
   (original: ot s1, constant 4 / tpage s2, y / return pointer s3). Also tried: inlining
   func_80012B6C, K&R definitions, s16 parameters, and shuffled declarations. */

/* Draw `value` in decimal at (x, y) with digit sprites cut from the strip at `strip`
   (VRAM rect, one w x h cell per digit), then set the strip's texture page */
DR_TPAGE *func_80012EA0(u_long *ot, SPRT *p, RECT *strip, s16 clut, s32 x, s32 y, u32 value, u8 *rgb) {
    s32 digits[16];
    s32 n;
    s32 i;
    s32 u;
    s32 v;
    SPRT *sprt;
    DR_TPAGE *tp;
    DR_TPAGE *dp;
    s32 tpage;

    n = 0;
    do {
        digits[n++] = value % 10;
        value /= 10;
    } while (value != 0);
    u = (s16)(strip->x % 64) * 4;
    v = (s16)(strip->y % 256);
    for (i = n - 1; i >= 0; i--) {
        sprt = p++;
        setSprt(sprt);
        sprt->w = strip->w;
        setXY0(sprt, x, y);
        sprt->h = strip->h;
        if (rgb != NULL) {
            setRGB0(sprt, rgb[0], rgb[1], rgb[2]);
        } else {
            sprt->r0 = sprt->g0 = sprt->b0 = 0x80;
        }
        sprt->v0 = v;
        sprt->clut = clut;
        sprt->u0 = u + digits[i] * strip->w;
        addPrim(ot, sprt);
        x += strip->w;
    }
    dp = (DR_TPAGE *)p;
    tp = dp++;
    setlen(tp, 1);
    tpage = ((strip->y & 0x100) >> 4) | ((strip->x & 0x3FF) >> 6);
    tp->code[0] = 0xE1000000 |
                  ((GetGraphType() == 1 || GetGraphType() == 2) ? tpage & 0x27FF : tpage & 0x9FF);
    addPrim(ot, tp);
    return dp;
}
