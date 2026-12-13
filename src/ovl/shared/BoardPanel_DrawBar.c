typedef struct { s16 v[10]; } S80090920_H;
extern s16 g_BoardBarHeights[10]; /* height of each segment */

#ifdef NON_MATCHING
/* A bar of n pixels at (x, y) in 9-pixel segments of growing height,
   shaded from colour c[0..2] to c[4..6] (semi-transparent quads) */
void *BoardPanel_DrawBar(u_long *ot, POLY_F4 *p, s32 x, s32 y, s32 n, u8 *c) {
    s16 h[10];
    s32 dr, dg, db, i, x0, x1, full, rem;

    *(S80090920_H *)h = *(S80090920_H *)g_BoardBarHeights;
    dr = (c[4] - c[0]) / 10;
    dg = (c[5] - c[1]) / 10;
    db = (c[6] - c[2]) / 10;
    full = (s16)(n / 9);
    for (i = 0; i < full; i++) {
        setPolyF4(p);
        setSemiTrans(p, 1);
        p->r0 = c[0] + i * dr;
        p->g0 = c[1] + i * dg;
        p->b0 = c[2] + i * db;
        x0 = x - 0xA0 + i * 9;
        x1 = x0 + 8;
        p->x0 = x0;
        p->y0 = y - (h[i] + 0x78);
        p->x1 = x1;
        p->y1 = y - (h[i] + 0x78);
        p->x2 = x0;
        p->y2 = y - 0x78;
        p->x3 = x1;
        p->y3 = y - 0x78;
        addPrim(ot, p);
        p++;
    }
    i = (u16)n / 9;
    rem = (u16)n % 9;
    if (rem != 0) {
        setPolyF4(p);
        setSemiTrans(p, 1);
        p->r0 = c[0] + i * (s16)dr;
        p->g0 = c[1] + i * (s16)dg;
        p->b0 = c[2] + i * (s16)db;
        x0 = x - 0xA0 + i * 9;
        x1 = x0 + rem;
        p->x0 = x0;
        p->y0 = y - (h[i] + 0x78);
        p->x1 = x1;
        p->y1 = y - (h[i] + 0x78);
        p->x2 = x0;
        p->y2 = y - 0x78;
        p->x3 = x1;
        p->y3 = y - 0x78;
        addPrim(ot, p);
        p++;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardPanel_DrawBar);
#endif
