extern MATRIX g_GsViewMatrix;
extern POLY_FT4 g_ShadowPicture; /* the shadow, set up by Shadow_Init */
extern long RotTransPers4();
#ifdef PORT
extern void port_soft(void *prim, int what, int n); /* port/gpu.c: drawn soft */
extern int port_soft_on(void);                       /* port/gpu.c: the modern picture */
#endif

#ifdef NON_MATCHING
/* Draw the shadow flat on the ground under the rider r (the rider's own
   matrix is the current one) */
void Shadow_Draw(DrawTable *w, Rider *r, s32 shift) {
    SVECTOR v[4];
    POLY_FT4 *p = (POLY_FT4 *)g_NextPrim;
    s32 y = r->last.pos[1];
    s32 gnd, otz, i;
    long depth, flag;

    memset(v, 0, sizeof(v));
    for (i = 0; i < 4; i++) {
        v[i].vx = i < 2 ? 0x60 : -0x60;
        v[i].vz = i & 1 ? -0x60 : 0x60;
#ifdef PORT
        if (port_soft_on()) { /* larger, as the blurred edge takes some of it away */
            v[i].vx = v[i].vx * 17 / 12;
            v[i].vz = v[i].vz * 17 / 12;
        }
#endif
    }
    PushMatrix();
    SetRotMatrix(&g_GsViewMatrix);
    *p = g_ShadowPicture;
    if (r->last.air == 0) {
        gnd = y;
    } else if (r->slide.slope == -1) {
        gnd = r->slide.height;
    } else {
        gnd = r->last.height;
    }
    for (i = 0; i < 4; i++) {
        v[i].vy = gnd - y;
    }
    otz = RotTransPers4(&v[0], &v[1], &v[2], &v[3], &p->x0, &p->x1, &p->x2, &p->x3, &depth, &flag);
    if (flag >= 0) {
        setSemiTrans(p, 1);
#ifdef PORT
        port_soft(p, 0x5B, 0); /* VIDEO_SOFT_SHADOW */
#endif
        addPrim((u32 *)w->org + (otz >> shift), p);
        p++;
    }
    g_NextPrim = (u32 *)p;
    PopMatrix();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Shadow_Draw);
#endif
