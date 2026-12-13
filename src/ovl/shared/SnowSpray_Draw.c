/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern MATRIX g_GsViewMatrix;
extern void GsGetLs();
extern void SetTransMatrix();

#ifdef OVL_VS
#define SPRAY_CLEAR 0
#else
#define SPRAY_CLEAR 1
#endif

#ifdef NON_MATCHING
/* The snow spray behind the board: tr = {points (0x14 bytes: x, y, z,
   size at 0x10), count, head}. Each live point (between two points on odd
   frames) is projected and drawn as a semi-transparent textured quad that
   is tall near the board and shrinks along the trail, sorted by depth into
   the ordering table. coord is the board's coordinate system. */
void SnowSpray_Draw(u8 *ot, s32 *tr, void *coord) {
    POLY_FT4 *p = (POLY_FT4 *)g_NextPrim;
    u8 *pts = FROM32(u8 *, tr[0]);
    s32 n = tr[1];
    s32 two3 = n * 2 / 3;
    MATRIX m;
    SVECTOR sv;
    s16 sxy[2];
    long otz, interp, flag;
    s32 i, k, a, b, h, w, sz, ww, hh, x;
    s16 *pa, *pb;

    PushMatrix();
    GsGetLs(coord, &m);
    SetRotMatrix(&g_GsViewMatrix);
    SetTransMatrix(&m);
    for (i = 0; i < n - 1; i++) {
        a = (tr[2] + i + 1) % n;
        b = (tr[2] + i + 2) % n;
        pa = (s16 *)(pts + a * 0x14);
        pb = (s16 *)(pts + b * 0x14);
        if (*(s32 *)(pa + 8) <= 0) {
            continue;
        }
        if (tr[2] & 1) {
            sv.vx = (pa[0] + pb[0]) / 2;
            sv.vy = (pa[1] + pb[1]) / 2;
            sv.vz = (pa[2] + pb[2]) / 2;
            k = i * 2 + 1;
        } else {
            sv.vx = pa[0];
            sv.vy = pa[1];
            sv.vz = pa[2];
            sv.pad = pa[3];
            k = i * 2;
        }
        otz = RotTransPers(&sv, (long *)sxy, &interp, &flag);
        setPolyFT4(p);
        setSemiTrans(p, SPRAY_CLEAR);
        p->u0 = 0;
        p->v0 = 0xBC;
        p->u1 = 0x3F;
        p->v1 = 0xBC;
        p->u2 = 0;
        p->v2 = 0xFB;
        p->u3 = 0x3F;
        p->v3 = 0xFB;
        if (otz < 0x65) {
            continue;
        }
        if (i < two3) {
            h = (k + 2) * 0x50 / (n - two3) * ReadGeomScreen();
        } else {
            h = ((n * 2 - k) * 0x32 / two3 + 0x78) * ReadGeomScreen();
        }
        h = h / otz / 4;
        w = ((n * 2 - k) * 0x23 + 0x78) * ReadGeomScreen() / otz / 4;
        sz = *(s32 *)(pts + i * 0x14 + 0x10);
        ww = (w * sz) >> 8;
        hh = (h * sz) >> 8;
        x = sxy[0] - ww / 2;
        p->x0 = x;
        p->y0 = sxy[1] - hh;
        p->x1 = x + ww;
        p->y1 = sxy[1] - hh;
        p->x2 = x;
        p->y2 = sxy[1];
        p->x3 = x + ww;
        p->y3 = sxy[1];
        setRGB0(p, 0x40, 0x40, 0x40);
        p->clut = 0x7435;
        p->tpage = 0x36;
        addPrim((u_long *)*(u8 **)(ot + 4) + (otz >> 4), p);
        p++;
    }
    g_NextPrim = (u32 *)p;
    PopMatrix();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, SnowSpray_Draw);
#endif
#undef SPRAY_CLEAR
