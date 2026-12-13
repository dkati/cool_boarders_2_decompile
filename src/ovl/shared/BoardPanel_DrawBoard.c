extern s32 OpenTMD();
extern s32 ReadTMD();
extern MATRIX *TransMatrix();
extern void SetTransMatrix();
extern void RotTransSV();
extern s32 RotAverageNclip4();
extern void GsSetLsMatrix();
extern void GsSetLightMatrix();

#ifdef NON_MATCHING
/* Draw up to 20 polygons of a TMD model as flat textured quads (palette
   row `row`, texture rows row * 64 lower): light it with rotation rot,
   then project it from a fixed camera. Returns the next free quad. */
void *BoardPanel_DrawBoard(u_long *ot, POLY_FT4 *p, u_long *tmd, SVECTOR *rot, s32 row) {
    u8 prim[0x80]; /* TMD_PRIM: uv at 0x18, vertices at 0x20 */
    MATRIX m;
    VECTOR tv;
    SVECTOR cam, t[4];
    s32 flag, otz, interp;
    s16 n, i;
    s32 dv = (s16)row << 6;
    POLY_FT4 *q;

    cam.vx = 0;
    cam.vy = 0;
    cam.vz = 0x100;
    n = OpenTMD(tmd, 0);
    if (n > 20) {
        n = 20;
    }
    for (i = 0; i < n; i++) {
        if (ReadTMD(prim) == 0) {
            break;
        }
        q = p;
        setPolyFT4(q);
        setRGB0(q, 0x80, 0x80, 0x80);
        q->tpage = GetTPage(1, 0, 0x180, 0);
        q->clut = GetClut(0x300, (s16)row + 0x1D6);
        q->u0 = prim[0x18];
        q->v0 = prim[0x19] + dv;
        q->u1 = prim[0x1A];
        q->v1 = prim[0x1B] + dv;
        q->u2 = prim[0x1C];
        q->v2 = prim[0x1D] + dv;
        q->u3 = prim[0x1E];
        q->v3 = prim[0x1F] + dv;
        p++;
        tv.vx = 0;
        tv.vy = 0;
        tv.vz = 0;
        RotMatrix(rot, &m);
        TransMatrix(&m, &tv);
        GsSetLsMatrix(&m);
        GsSetLightMatrix(&m);
        RotTransSV(prim + 0x20, &t[0], &flag);
        RotTransSV(prim + 0x28, &t[1], &flag);
        RotTransSV(prim + 0x30, &t[2], &flag);
        RotTransSV(prim + 0x38, &t[3], &flag);
        tv.vx = -0x280;
        tv.vy = 0x1E0;
        tv.vz = 0x1E00;
        RotMatrix(&cam, &m);
        TransMatrix(&m, &tv);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        if (RotAverageNclip4(&t[0], &t[1], &t[2], &t[3], &q->x0, &q->x1, &q->x2, &q->x3, &interp, &otz, &flag) > 0 &&
            otz > 0) {
            addPrim(ot, q);
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardPanel_DrawBoard);
#endif
