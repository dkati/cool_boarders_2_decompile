extern POLY_GT4 g_PlaceDigit; /* the gauge picture */

#ifdef NON_MATCHING
/* The digit of place n (1-8) at (x, y): blue while it is good enough (at most
   `lit`, or no limit), else yellow */
void Hud_DrawPlaceDigit(u32 *ot, s32 n, s32 lit, s32 x, s32 y) {
    POLY_GT4 *p = (POLY_GT4 *)g_NextPrim;
    s32 du = g_PlaceDigit.u1 - g_PlaceDigit.u0;
    s16 w = ((s16 *)g_DigitSizes)[6];
    s16 h = ((s16 *)g_DigitSizes)[7];
    s16 x0;
    s16 y0;
    u8 u;

    *p = g_PlaceDigit;
    x0 = x - w / 2;
    y0 = y - h;
    if (n <= 0) {
        n = 1;
    }
    if (n >= 9) {
        n = 8;
    }
    if (lit <= 0 || lit >= n) {
        ((POLY_GT4 *)g_NextPrim)->g0 = 0x30;
        ((POLY_GT4 *)g_NextPrim)->g1 = 0x30;
        ((POLY_GT4 *)g_NextPrim)->r0 = 0;
        ((POLY_GT4 *)g_NextPrim)->b0 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->r1 = 0;
        ((POLY_GT4 *)g_NextPrim)->b1 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->r2 = 0;
        ((POLY_GT4 *)g_NextPrim)->g2 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->b2 = 0x20;
        ((POLY_GT4 *)g_NextPrim)->r3 = 0;
        ((POLY_GT4 *)g_NextPrim)->g3 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->b3 = 0x20;
    } else {
        ((POLY_GT4 *)g_NextPrim)->r0 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->g0 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->b0 = 0;
        ((POLY_GT4 *)g_NextPrim)->r1 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->g1 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->b1 = 0;
        ((POLY_GT4 *)g_NextPrim)->r2 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->g2 = 0;
        ((POLY_GT4 *)g_NextPrim)->b2 = 0;
        ((POLY_GT4 *)g_NextPrim)->r3 = 0x80;
        ((POLY_GT4 *)g_NextPrim)->g3 = 0;
        ((POLY_GT4 *)g_NextPrim)->b3 = 0;
    }
    p = (POLY_GT4 *)g_NextPrim;
    p->v2 = p->v3 = g_PlaceDigit.v0 + (g_PlaceDigit.v2 - g_PlaceDigit.v0);
    p->v0 = p->v1 = g_PlaceDigit.v0;
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x0 + w;
    p->y1 = y0;
    p->x2 = x0;
    p->y2 = y0 + h;
    p->x3 = x0 + w;
    p->y3 = y0 + h;
    u = g_PlaceDigit.u0 + (n - 1) * du;
    p->u1 = p->u3 = u + du;
    p->u0 = p->u2 = u;
    addPrim(ot, p);
    g_NextPrim = (u32 *)(p + 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawPlaceDigit);
#endif
