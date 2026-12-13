#ifdef NON_MATCHING
/* Three sprites of the board-stats panel: two fixed labels, then the name
   of board kind (one of three) */
void *BoardPanel_DrawName(u_long *ot, SPRT *p, s32 kind) {
    s16 t[8][5];
    s16 i;

    t[0][0] = 0x3C0; t[0][1] = 0x3C0; t[0][2] = 0x3D0; t[0][3] = 0x3E0; t[0][4] = 0x3F0; /* palette x */
    t[1][0] = 0x1D2; t[1][1] = 0x1D2; t[1][2] = 0x1D2; t[1][3] = 0x1D2; t[1][4] = 0x1D2; /* palette y */
    t[2][0] = 0;     t[2][1] = 0x48;  t[2][2] = 0x80;  t[2][3] = 0x80;  t[2][4] = 0x80;  /* u */
    t[3][0] = 0x88;  t[3][1] = 0x88;  t[3][2] = 0x60;  t[3][3] = 0x70;  t[3][4] = 0x80;  /* v */
    t[4][0] = -0x80; t[4][1] = 0x48;  t[4][2] = -0x38; t[4][3] = -0x34; t[4][4] = -0x2C; /* x */
    t[5][0] = -0x48; t[5][1] = -0x48; t[5][2] = -0x48; t[5][3] = -0x48; t[5][4] = -0x48; /* y */
    t[6][0] = 0x48;  t[6][1] = 0x38;  t[6][2] = 0x80;  t[6][3] = 0x78;  t[6][4] = 0x68;  /* w */
    t[7][0] = 0x10;  t[7][1] = 0x10;  t[7][2] = 0x10;  t[7][3] = 0x10;  t[7][4] = 0x10;  /* h */
    for (i = 0; i < 2; i++) {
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
    kind += 2;
    setSprt(p);
    setRGB0(p, 0x80, 0x80, 0x80);
    p->clut = GetClut(t[0][kind], t[1][kind]);
    p->u0 = t[2][kind];
    p->v0 = t[3][kind];
    p->x0 = t[4][kind];
    p->y0 = t[5][kind];
    p->w = t[6][kind];
    p->h = t[7][kind];
    addPrim(ot, p);
    return p + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardPanel_DrawName);
#endif
