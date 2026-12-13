/* The waterfall of course 2: two layers of two parts (the edge and the fall),
   that run down at different speeds */
typedef struct {
    POLY_GT4 *p;
    SVECTOR v[4]; /* 0x4 */
    SVECTOR n[4]; /* 0x24 */
    s16 scroll;   /* 0x44 */
    s16 speed;
} WaterfallSide; /* 0x48 */
extern WaterfallSide g_Waterfall[4];
extern DR_TWIN g_WaterfallWindow[2]; /* one per display buffer */
extern DR_TWIN g_WaterfallWindowOff[2];
extern s32 GsGetActiveBuff();
extern s32 RotAverage4();
extern void NormalColor();
extern void SetTexWindow();

#ifdef NON_MATCHING
/* Draw the waterfall: 4 shaded, see-through quads with a running picture. Their GPU
   packets go to p; returns the next free one. */
u32 *Waterfall_Draw(DrawTable *ot, s32 a1, u32 *p, s32 shift) {
    s32 buf = GsGetActiveBuff();
    WaterfallSide *q;
    POLY_GT4 *g;
    CVECTOR c[4];
    s16 win[4];
    s32 i, j, depth, flag, otz = 0;
    u32 *e;

    for (i = 0, q = g_Waterfall; i < 4; i++, q++) {
        q->scroll -= q->speed;
        if (q->scroll == 0) {
            q->scroll = 0x80;
        }
    }
    for (i = 0, q = g_Waterfall; i < 4; i++, q++) {
        g = q->p = (POLY_GT4 *)p;
        p = (u32 *)(g + 1);
        setPolyGT4(g);
        setSemiTrans(g, 1);
        g->tpage = GetTPage(0, 1, 0x2C0, 0x100);
        g->clut = GetClut(0x330, 0x1C2);
        g->u0 = g->u2 = 0;
        g->u1 = g->u3 = 0x5F;
        g->v0 = g->v1 = q->scroll;
        g->v2 = g->v3 = q->scroll + 0x7F;
        otz += RotAverage4(&q->v[0], &q->v[1], &q->v[2], &q->v[3], &g->x0, &g->x1, &g->x2, &g->x3, &depth, &flag);
    }
    otz /= 4;
    if (otz <= 0) {
        return p;
    }
    for (i = 0, q = g_Waterfall; i < 4; i++, q++) {
        g = q->p;
        for (j = 0; j < 4; j++) {
            NormalColor(&q->n[j], &c[j]);
        }
        g->r0 = c[0].r * 80 / 100;
        g->g0 = c[0].g * 80 / 100;
        g->b0 = c[0].b * 80 / 100;
        g->r1 = c[1].r * 80 / 100;
        g->g1 = c[1].g * 80 / 100;
        g->b1 = c[1].b * 80 / 100;
        g->r2 = c[2].r * 80 / 100;
        g->g2 = c[2].g * 80 / 100;
        g->b2 = c[2].b * 80 / 100;
        g->r3 = c[3].r * 80 / 100;
        g->g3 = c[3].g * 80 / 100;
        g->b3 = c[3].b * 80 / 100;
    }
    /* drawn last first: the texture window, the quads, the window off */
    e = ot->org + (otz >> shift);
    win[0] = 0;
    win[1] = 0;
    win[2] = 0x100;
    win[3] = 0x100;
    SetTexWindow(&g_WaterfallWindowOff[buf], win);
    addPrim(e, &g_WaterfallWindowOff[buf]);
    for (i = 0; i < 4; i++) {
        addPrim(e, g_Waterfall[i].p);
    }
    win[0] = 0;
    win[1] = 0x80;
    win[2] = 0x20;
    win[3] = 0x80;
    SetTexWindow(&g_WaterfallWindow[buf], win);
    addPrim(e, &g_WaterfallWindow[buf]);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Waterfall_Draw);
#endif
