typedef struct {
    u8 u, v;
    s16 w, h;
    u16 clut;
    u16 tpage;
} S8007D65C_D;

#ifdef NON_MATCHING
/* A textured rectangle (POLY_FT4) centred on x = 0 */
POLY_FT4 *s_comb_8007D65C(u32 *ot, POLY_FT4 *p, s32 y, S8007D65C_D *d, s32 dy) {
    s16 y2;

    setlen(p, 9);
    p->code = 0x2C;
    p->x0 = p->x2 = -d->w / 2;
    p->x1 = p->x3 = (d->w + 1) / 2;
    y2 = (d->h + 1) / 2 + y;
    p->y2 = p->y3 = y2;
    p->y0 = p->y1 = y2 + dy;
    p->u0 = p->u2 = d->u;
    p->u1 = p->u3 = d->u + d->w;
    p->v0 = p->v1 = d->v;
    p->v2 = p->v3 = d->v + d->h;
    p->clut = d->clut;
    p->r0 = p->g0 = p->b0 = 0x80;
    p->tpage = d->tpage;
    addPrim(ot, p);
    return p + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007D65C);
#endif
