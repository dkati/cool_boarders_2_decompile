#ifdef NON_MATCHING
/* A textured quad rotated by ang and scaled by scale (4096 = 1) */
POLY_FT4 *StartSign_DrawTurned(u32 *ot, POLY_FT4 *p, s32 ang, s32 scale) {
    s32 s = rsin(ang);
    s32 c = rcos(ang);
    s32 x0 = scale * -39 >> 12;
    s32 cx0 = c * x0;
    s32 y0 = scale * -15 >> 12;
    s32 sy0 = s * y0;
    s32 sx0 = s * x0;
    s32 cy0 = c * y0;
    s32 x1 = scale * 40 >> 12;
    s32 cx1 = c * x1;
    s32 sx1 = s * x1;
    s32 y1 = scale * 16 >> 12;
    s32 sy1 = s * y1;
    s32 cy1 = c * y1;

    setlen(p, 9);
    p->code = 0x2C;
    p->v1 = p->v0 = 0x30;
    p->clut = 0x7370;
    p->tpage = 0x16;
    p->u3 = p->u1 = 0x4F;
    p->v3 = p->v2 = 0x4F;
    p->u2 = 0;
    p->u0 = 0;
    p->r0 = p->g0 = p->b0 = 0x80;
    p->x0 = (cx0 - sy0) >> 12;
    p->y0 = ((sx0 + cy0) >> 12) - 0x20;
    p->x1 = (cx1 - sy0) >> 12;
    p->y1 = ((sx1 + cy0) >> 12) - 0x20;
    p->x2 = (cx0 - sy1) >> 12;
    p->x3 = (cx1 - sy1) >> 12;
    p->y2 = ((sx0 + cy1) >> 12) - 0x20;
    p->y3 = ((sx1 + cy1) >> 12) - 0x20;
    addPrim(ot, p);
    return p + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, StartSign_DrawTurned);
#endif
