#ifdef NON_MATCHING
/* A w x 16 picture scaled (8 = 1) around (cx, cy) */
static void s_comb_8007C8E8_q(u32 *ot, POLY_FT4 *p, s32 cx, s32 cy, s32 w, s32 u, s32 v, s32 scale) {
    s32 sw = scale * w >> 3;
    s32 sh = scale * 16 >> 3;

    p->x0 = p->x2 = cx - sw / 2;
    p->x1 = p->x3 = cx + (sw + 1) / 2;
    p->y0 = p->y1 = cy - sh / 2;
    p->y2 = p->y3 = cy + (sh + 1) / 2;
    p->u0 = p->u2 = u;
    p->u1 = p->u3 = u + w;
    p->v0 = p->v1 = v;
    p->v2 = p->v3 = v + 16;
    if (scale > 8) {
        p->u1--;
        p->u3--;
        p->v2--;
        p->v3--;
    }
    p->clut = 0x7332;
    p->tpage = 0x36;
    p->r0 = p->g0 = p->b0 = 0x80;
    addPrim(ot, p);
}

/* Draw `val` in the big digits with its see-through unit picture; each
   flies in from below and big (last digit first, the unit at frame 8) */
POLY_FT4 *JumpPoints_DrawGrowing(u32 *ot, POLY_FT4 *p, s32 val, s32 t) {
    s32 start = 8, x = 6, n = t - 8;
    s32 d;

    if (n >= 0) {
        d = n < 6 ? 6 - n : 0;
        setPolyFT4(p);
        setSemiTrans(p, 1);
        s_comb_8007C8E8_q(ot, p++, 0x18 + d * d * 4, d * d * 2 - 0x18, 0x18, 0x90, 0x2C, d * 6 + 8);
    }
    do {
        start -= 2;
        n = t - start;
        if (n >= 0) {
            d = n < 6 ? 6 - n : 0;
            setPolyFT4(p);
            s_comb_8007C8E8_q(ot, p++, x + x * (d * d * 2) / 12, d * d * 2 - 0x18, 0xC, val % 10 * 0xC + 0x80,
                              0xB0, d * 6 + 8);
        }
        val /= 10;
        x -= 0xC;
    } while (val > 0);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, JumpPoints_DrawGrowing);
#endif
