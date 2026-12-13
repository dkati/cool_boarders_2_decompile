#ifdef NON_MATCHING
/* One font character at double size (POLY_FT4) */
void BigText_DrawLetter(u32 *ot, ShFont *c) {
    POLY_FT4 *p = (POLY_FT4 *)g_NextPrim;
    s16 x = c->x;
    s16 y = c->y;
    u8 u = c->u;
    u8 v = c->v;
    s16 w = c->charW;
    s16 h = c->charH;

    setlen(p, 9);
    p->code = 0x2C;
    p->clut = GetClut(0x3E0, 0x1CC);
    p->tpage = GetTPage(0, 0, 0x140, 0x100);
    p->r0 = c->r;
    p->g0 = c->g;
    p->v0 = v;
    p->v1 = v;
    p->y0 = y;
    p->y1 = y;
    p->u0 = u;
    p->u1 = u + (w - 1);
    p->u2 = u;
    p->v2 = v + (h - 1);
    p->u3 = u + (w - 1);
    p->v3 = v + (h - 1);
    p->x0 = x;
    p->x1 = x + w * 2;
    p->x2 = x;
    p->y2 = y + h * 2;
    p->x3 = x + w * 2;
    p->y3 = y + h * 2;
    p->b0 = c->b;
    addPrim(ot, p);
    g_NextPrim = (u32 *)(p + 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigText_DrawLetter);
#endif
