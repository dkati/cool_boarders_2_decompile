/* Near-match draft (steps 61, 80). Same instructions, one too few (147 vs 148).
   Step 80 fixes: w/h are stored before x/y, u0 before v0/clut, and the return
   pointer `dp = tp + 1` is computed before the GetGraphType calls (keeps y in s3
   like the original). Left: the original keeps ot in s1 and shares s2 between the
   constant 4 and tpage, and reads `value` into a0. Tried reusing u/v/i/n/x/value
   for tpage (worse). Earlier: inlining func_80012B6C, K&R, s16 params. */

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
        sprt->h = strip->h;
        setXY0(sprt, x, y);
        if (rgb != NULL) {
            setRGB0(sprt, rgb[0], rgb[1], rgb[2]);
        } else {
            sprt->r0 = sprt->g0 = sprt->b0 = 0x80;
        }
        sprt->u0 = u + digits[i] * strip->w;
        sprt->v0 = v;
        sprt->clut = clut;
        addPrim(ot, sprt);
        x += strip->w;
    }
    tp = (DR_TPAGE *)p;
    dp = tp + 1;
    setlen(tp, 1);
    tpage = ((strip->y & 0x100) >> 4) | ((strip->x & 0x3FF) >> 6);
    tp->code[0] = 0xE1000000 |
                  ((GetGraphType() == 1 || GetGraphType() == 2) ? tpage & 0x27FF : tpage & 0x9FF);
    addPrim(ot, tp);
    return dp;
}
