#ifdef NON_MATCHING
/* Three sprites of a HUD panel (positions and texture cells from a table) */
SPRT *BoardPanel_DrawLabels(u_long *ot, SPRT *p) {
    s16 t[8][4];
    s16 i;

    t[0][0] = 0x320; t[0][1] = 0x320; t[0][2] = 0x320; /* palette x */
    t[1][0] = 0x1D3; t[1][1] = 0x1D3; t[1][2] = 0x1D3; /* palette y */
    t[2][0] = 0;     t[2][1] = 0x28;  t[2][2] = 0x50;  /* u */
    t[3][0] = 0xA4;  t[3][1] = 0x98;  t[3][2] = 0xA4;  /* v */
    t[4][0] = 0x3C;  t[4][1] = 0x3C;  t[4][2] = 0x3C;  /* x */
    t[5][0] = -8;    t[5][1] = 0x26;  t[5][2] = 0x54;  /* y */
    t[6][0] = 0x50;  t[6][1] = 0x50;  t[6][2] = 0x50;  /* w */
    t[7][0] = 0xC;   t[7][1] = 0xC;   t[7][2] = 0xC;   /* h */
    for (i = 0; i < 3; i++) {
        setSprt(p);
        setRGB0(p, 0x80, 0x80, 0x80);
        p->clut = GetClut(t[0][i], t[1][i]);
        p->u0 = t[2][i];
        p->v0 = t[3][i];
        p->x0 = t[4][i];
        p->y0 = t[5][i];
        p->w = t[6][i];
        p->h = t[7][i];
        addPrim(ot, p);
        p++;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardPanel_DrawLabels);
#endif
