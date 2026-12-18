/* for: comb free vs */
extern s32 g_ScratchUsed;
extern void GsSetProjection();
extern void GsSortObject4();
extern void GsGetLw();
extern void GsGetLs();
extern void GsSetLightMatrix();
extern void GsSetLsMatrix();
extern MATRIX *ScaleMatrix();
#ifdef PORT
extern s32 port_arrow_between[3]; /* port/between.c */
extern void port_weather_not(u32 *p, u32 *to); /* port/gpu.c */
#endif

#ifdef OVL_VS
#define VIEW_DIST 0x249
#else
#define VIEW_DIST 0x200
#endif

#ifdef NON_MATCHING
/* The arrow above the rider pointing down the course: aim at the triangle
   two steps ahead of the rider's (turning at most 0x5B a frame from prev),
   grow it in over 12 frames (*grow counts up while dir == -1, down
   otherwise; hold freezes it), draw obj. Returns the new angle. */
s32 Rider_DrawArrow(u_long *ot, s32 *grow, s32 hold, Rider *r, SceneObject *obj, s32 prev, s32 dir, s32 shift) {
    Camera *cam = r->camera;
    s16 mode = cam->view;
    s16 mode_was = cam->lastView;
    s32 view[8];
    MATRIX m;
    VECTOR sc;
    Coord2 *c;
    s32 full = 0, a, n, i, k, d, sz;
    s16 *t;

    view[0] = 0;
    view[1] = 0;
    view[2] = VIEW_DIST;
    view[3] = 0;
    view[4] = 0;
    view[5] = 0;
    view[6] = 0;
    view[7] = 0;
#ifdef PORT
    *(volatile s32 *)0x80000000 = 0; /* the PS1 code writes 0 to address 0 */
#else
    *(volatile s32 *)0 = 0;
#endif
    GsSetProjection(400);
    GsSetRefView2(view);
    n = r->last.piece;
    for (i = 0; i < 3; i++) {
        if (n < r->pieceTurn[i]) {
            n = r->pieceTurn[i];
        }
    }
    for (k = 0; k < 2; k++) {
        t = g_CoursePieces[n].next;
        for (i = 0; i < 3; i++) {
            if (n < t[i]) {
                n = t[i];
            }
        }
    }
        a = ratan2(r->last.pos[0] - g_CoursePieces[n].pos[0], r->last.pos[2] - g_CoursePieces[n].pos[2]) - cam->turnY;
    if (mode == 1 || mode == 5) {
        if (r->switched == 0) {
            a = a - r->turn.vy;
        } else {
            a = a + 0x800 - r->turn.vy;
        }
    }
    a = (-a << 20) >> 20;
    if (mode != mode_was) {
        prev = a;
    }
    d = ((a - prev) << 20) >> 20;
    if (d > 0x5B) {
        a = prev + 0x5B;
    } else if (d < -0x5B) {
        a = prev - 0x5B;
    }
    a = (a << 20) >> 20;
#ifdef PORT
    if (port_arrow_between[0]) { /* the picture between two moments (Hud_Draw.c): the angle halfway */
        a = port_arrow_between[1];
    }
#endif
    c = FROM32(Coord2 *, obj->coord);
    c->coord = g_IdentityMatrix;
    RotMatrixZ(a, &c->coord);
    RotMatrixX(0x288, &c->coord);
    c->flag = 0;
    GsGetLw(c, &m);
    GsSetLightMatrix(&m);
    if (*grow > 0) {
        sz = *grow * 0x160;
        if (sz > 0x1000) {
            sz = 0x1000;
            full = -1;
        }
    } else {
        *grow = 0;
        sz = 0;
    }
#ifdef PORT
    if (port_arrow_between[0]) { /* the picture between two moments (Hud_Draw.c): its size, the angle is above */
        sz = port_arrow_between[2];
    }
#endif
    sc.vx = sz;
    sc.vy = sz;
    sc.vz = sz;
    ScaleMatrix(&c->coord, &sc);
    c->coord.t[0] = 3;
    c->coord.t[1] = -0x50;
    c->flag = 0;
    GsGetLs(c, &m);
    GsSetLsMatrix(&m);
#ifdef PORT
    {
        u32 *from = g_NextPrim;
        GsSortObject4(obj, ot, shift, (u8 *)0x1F800000 + g_ScratchUsed * 4);
        port_weather_not(from, g_NextPrim);
    }
#else
    GsSortObject4(obj, ot, shift, (u8 *)0x1F800000 + g_ScratchUsed * 4);
#endif
    if (hold == 0) {
        if (dir == -1) {
            if (full == -1) {
                *grow = 0x1E;
            } else if (*grow < 0x1E) {
                *grow += 1;
            }
        } else {
            *grow -= 1;
        }
    }
    GsSetProjection(cam->projection);
    return a;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_DrawArrow);
#endif
#undef VIEW_DIST
