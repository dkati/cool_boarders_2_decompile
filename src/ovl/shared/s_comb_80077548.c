extern POLY_GT4 sd_comb_800A4D1C; /* the gauge picture */

#ifdef NON_MATCHING
/* A gauge with n steps (1-8) at (x, y); lit (1..n-1) shows it yellow,
   else blue */
void s_comb_80077548(u32 *ot, s32 n, s32 lit, s32 x, s32 y) {
    POLY_GT4 *p = (POLY_GT4 *)D_80058ACC;
    s32 du = sd_comb_800A4D1C.u1 - sd_comb_800A4D1C.u0;
    s16 w = ((s16 *)sd_comb_800A4D18)[6];
    s16 h = ((s16 *)sd_comb_800A4D18)[7];
    s16 x0;
    s16 y0;
    u8 u;

    *p = sd_comb_800A4D1C;
    x0 = x - w / 2;
    y0 = y - h;
    if (n <= 0) {
        n = 1;
    }
    if (n >= 9) {
        n = 8;
    }
    if (lit <= 0 || lit >= n) {
        ((POLY_GT4 *)D_80058ACC)->g0 = 0x30;
        ((POLY_GT4 *)D_80058ACC)->g1 = 0x30;
        ((POLY_GT4 *)D_80058ACC)->r0 = 0;
        ((POLY_GT4 *)D_80058ACC)->b0 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->r1 = 0;
        ((POLY_GT4 *)D_80058ACC)->b1 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->r2 = 0;
        ((POLY_GT4 *)D_80058ACC)->g2 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->b2 = 0x20;
        ((POLY_GT4 *)D_80058ACC)->r3 = 0;
        ((POLY_GT4 *)D_80058ACC)->g3 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->b3 = 0x20;
    } else {
        ((POLY_GT4 *)D_80058ACC)->r0 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->g0 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->b0 = 0;
        ((POLY_GT4 *)D_80058ACC)->r1 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->g1 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->b1 = 0;
        ((POLY_GT4 *)D_80058ACC)->r2 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->g2 = 0;
        ((POLY_GT4 *)D_80058ACC)->b2 = 0;
        ((POLY_GT4 *)D_80058ACC)->r3 = 0x80;
        ((POLY_GT4 *)D_80058ACC)->g3 = 0;
        ((POLY_GT4 *)D_80058ACC)->b3 = 0;
    }
    p = (POLY_GT4 *)D_80058ACC;
    p->v2 = p->v3 = sd_comb_800A4D1C.v0 + (sd_comb_800A4D1C.v2 - sd_comb_800A4D1C.v0);
    p->v0 = p->v1 = sd_comb_800A4D1C.v0;
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x0 + w;
    p->y1 = y0;
    p->x2 = x0;
    p->y2 = y0 + h;
    p->x3 = x0 + w;
    p->y3 = y0 + h;
    u = sd_comb_800A4D1C.u0 + (n - 1) * du;
    p->u1 = p->u3 = u + du;
    p->u0 = p->u2 = u;
    addPrim(ot, p);
    D_80058ACC = (u32 *)(p + 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80077548);
#endif
