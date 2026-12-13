#ifdef NON_MATCHING
/* A number (0-999) as scaled digit quads centred on (x, y), right to left;
   scale is 4.12 fixed point, rgb NULL for grey. Returns the next free
   primitive. */
POLY_FT4 *MatchPanel_DrawNumber(u_long *ot, POLY_FT4 *p, s32 x, s32 y, s32 scale, u8 *rgb, s32 val) {
    s32 w, tw, th, y0, y1, cx, x0, x1;

    if (val < 10) {
        w = 8;
    } else if (val < 100) {
        w = 12;
    } else {
        w = 16;
        if (val >= 1000) {
            val = 999;
        }
    }
    cx = w + x;
    tw = (scale * 8) >> 12;
    th = (scale * 16) >> 12;
    y0 = y - th / 2;
    y1 = y0 + th;
    do {
        x0 = cx - tw / 2;
        x1 = x0 + tw;
        setPolyFT4(p);
        p->y0 = p->y1 = y0;
        p->x0 = p->x2 = x0;
        p->x1 = p->x3 = x1;
        p->y2 = p->y3 = y1;
        p->u0 = p->u2 = (val % 10) * 8 + 0x50;
        val /= 10;
        p->u1 = p->u3 = p->u0 + (scale > 0x1000 ? 7 : 8);
        p->v0 = p->v1 = 0x3C;
        p->v2 = p->v3 = scale > 0x1000 ? 0x4B : 0x4C;
        p->clut = 0x7376;
        p->tpage = 0x16;
        if (rgb == NULL) {
            p->r0 = p->g0 = p->b0 = 0x80;
        } else {
            p->r0 = rgb[0];
            p->g0 = rgb[1];
            p->b0 = rgb[2];
        }
        cx -= 8;
        addPrim(ot, p);
        p++;
    } while (val > 0);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MatchPanel_DrawNumber);
#endif
