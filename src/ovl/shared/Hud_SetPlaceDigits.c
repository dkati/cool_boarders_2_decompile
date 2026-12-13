#ifdef NON_MATCHING
/* A 4-bit textured, shaded rectangle (POLY_GT4) at (0,0)-(sw,sh); the
   right edge is dark (blue 0) */
void Hud_SetPlaceDigits(POLY_GT4 *p, s32 vx, s32 vy, s32 cx, s32 cy, s32 w, s32 h, s32 sw, s32 sh) {
    s32 tx;
    u8 u;
    u8 u1;
    u8 v2;

    SetPolyGT4(p);
    tx = vx & 0xFFC0;
    p->clut = GetClut(cx, cy);
    p->tpage = GetTPage(0, 0, tx, vy & 0xFF00);
    u = (vx - tx) * 4;
    u1 = u + w;
    p->v0 = vy;
    p->v1 = vy;
    v2 = vy + (h - 1);
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->r1 = 0x80;
    p->g1 = 0x80;
    p->b1 = 0x80;
    p->r2 = 0x80;
    p->g2 = 0x80;
    p->b2 = 0;
    p->r3 = 0x80;
    p->g3 = 0x80;
    p->b3 = 0;
    p->u0 = u;
    p->u1 = u1;
    p->u2 = u;
    p->v2 = v2;
    p->u3 = u1;
    p->v3 = v2;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = sw;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = sh;
    p->x3 = sw;
    p->y3 = sh;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_SetPlaceDigits);
#endif
