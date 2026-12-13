extern s16 g_WaterfallCorners[2][4][3]; /* corners of the edge and the fall */
extern s16 g_WaterfallNormals[2][4][3]; /* their normals */

#ifdef NON_MATCHING
/* Swap two vectors, turning their x round */
static void s_WaterfallSwap(SVECTOR *a, SVECTOR *b) {
    s16 x = -a->vx, y = a->vy, z = a->vz;

    a->vx = -b->vx;
    a->vy = b->vy;
    a->vz = b->vz;
    b->vx = x;
    b->vy = y;
    b->vz = z;
}

/* Set up the waterfall, mirrored if asked to */
void Waterfall_SetUp(s16 mirror) {
    WaterfallSide *q;
    s32 i, j;
    s16 *s;

    g_Waterfall[0].speed = 4;
    g_Waterfall[1].speed = 4;
    g_Waterfall[2].speed = 2;
    g_Waterfall[3].speed = 2;
    for (i = 0, q = g_Waterfall; i < 4; i++, q++) {
        q->scroll = 0x80;
        for (j = 0; j < 4; j++) {
            s = g_WaterfallCorners[i % 2][j];
            q->v[j].vx = s[0];
            q->v[j].vy = s[1];
            q->v[j].vz = s[2];
            s = g_WaterfallNormals[i % 2][j];
            q->n[j].vx = s[0];
            q->n[j].vy = s[1];
            q->n[j].vz = s[2];
        }
        if (mirror != 0) {
            s_WaterfallSwap(&q->v[0], &q->v[1]);
            s_WaterfallSwap(&q->v[2], &q->v[3]);
            s_WaterfallSwap(&q->n[0], &q->n[1]);
            s_WaterfallSwap(&q->n[2], &q->n[3]);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Waterfall_SetUp);
#endif
