#ifdef NON_MATCHING
/* A w x 16 picture scaled around (cx, -24) */
static void s_comb_8007C550_q(u32 *ot, POLY_FT4 *p, s32 cx, s32 w, s32 u, s32 v, s32 scale) {
    s32 sw = scale * w >> 12;
    s32 sh = scale * 16 >> 12;

    setPolyFT4(p);
    p->x0 = p->x2 = cx - sw / 2;
    p->x1 = p->x3 = cx + (sw + 1) / 2;
    p->y0 = p->y1 = -0x18 - sh / 2;
    p->y2 = p->y3 = (sh + 1) / 2 - 0x18;
    p->u0 = p->u2 = u;
    p->u1 = p->u3 = u + w;
    p->v0 = p->v1 = v;
    p->v2 = p->v3 = v + 16;
    if (scale > 0x1000) {
        p->u1--;
        p->u3--;
        p->v2--;
        p->v3--;
    }
    p->clut = 0x7332;
    p->tpage = 0x16;
    p->r0 = p->g0 = p->b0 = 0x80;
    addPrim(ot, p);
}

/* Draw `val` in the big digits with its unit picture, popping in one after
   the other (last digit first, the unit at frame 8); t is the frame */
POLY_FT4 *JumpPoints_DrawScaled(u32 *ot, POLY_FT4 *p, s32 val, s32 t) {
    s32 start = 8, x = 6, n = t - 8;

    if (n >= 0) {
        s_comb_8007C550_q(ot, p++, 0x18, 0x18, 0x90, 0x2C, n < 4 ? n * 0x780 : 0x1000);
    }
    do {
        start -= 2;
        n = t - start;
        if (n >= 0) {
            s_comb_8007C550_q(ot, p++, x, 0xC, val % 10 * 0xC + 0x80, 0xB0, n < 4 ? n << 11 : 0x1000);
        }
        val /= 10;
        x -= 0xC;
    } while (val > 0);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, JumpPoints_DrawScaled);
#endif
