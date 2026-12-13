extern MATRIX g_GsViewMatrix;
extern POLY_FT4 g_ShadowPicture; /* the shadow, set up by Shadow_Init */
extern long RotTransPers4();

#ifdef NON_MATCHING
/* Draw the shadow flat on the ground under the rider r (the rider's own
   matrix is the current one) */
void Shadow_Draw(ShGsOT *w, u8 *r, s32 shift) {
    SVECTOR v[4];
    POLY_FT4 *p = (POLY_FT4 *)g_NextPrim;
    s32 y = *(s32 *)(r + 0x88);
    s32 gnd, otz, i;
    long depth, flag;

    memset(v, 0, sizeof(v));
    for (i = 0; i < 4; i++) {
        v[i].vx = i < 2 ? 0x60 : -0x60;
        v[i].vz = i & 1 ? -0x60 : 0x60;
    }
    PushMatrix();
    SetRotMatrix(&g_GsViewMatrix);
    *p = g_ShadowPicture;
    if (*(s16 *)(r + RIDER_LAST_AIR) == 0) {
        gnd = y;
    } else if (*(s32 *)(r + 0x148) == -1) {
        gnd = *(s32 *)(r + 0x17C);
    } else {
        gnd = *(s32 *)(r + 0xCC);
    }
    for (i = 0; i < 4; i++) {
        v[i].vy = gnd - y;
    }
    otz = RotTransPers4(&v[0], &v[1], &v[2], &v[3], &p->x0, &p->x1, &p->x2, &p->x3, &depth, &flag);
    if (flag >= 0) {
        setSemiTrans(p, 1);
        addPrim((u32 *)w->org + (otz >> shift), p);
        p++;
    }
    g_NextPrim = (u32 *)p;
    PopMatrix();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Shadow_Draw);
#endif
