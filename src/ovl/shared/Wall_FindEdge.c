extern s32 Lines_Cross16(s16 *a, s16 *b, s16 *c, s16 *d, s16 *at);

#ifdef NON_MATCHING
/* Of the edges (first three corners) of a wall model's faces that the line
   from -> to crosses, find one and give its ends in a and b: mode 1 the
   longest, else the shortest (ends the other way round). Returns its
   length squared, -1 if no edge is crossed. */
s32 Wall_FindEdge(ModelObject *obj, s16 *from, s16 *to, SVECTOR *a, SVECTOR *b, s32 mode) {
    SVECTOR *verts = FROM32(SVECTOR *, obj->points);
    u8 *rec = FROM32(u8 *, obj->faces);
    u32 n = obj->faceCount;
    SVECTOR at;
    SVECTOR *v[4], *p, *q;
    s32 best = -1;
    s32 j, dx, dz, d;
    u32 i, k;

    for (i = 0; i < n; i++) {
        k = rec[3] - 0x20;
        if (k < 0x1E && Ground_FindFaceIn[k][0] != 0) {
            for (j = 0; j < 3; j++) {
                v[j] = &verts[*(u16 *)(rec + Ground_FindFaceIn[k][j + 1])];
            }
            rec += Ground_FindFaceIn[k][0];
        }
        v[3] = v[0];
        for (j = 0; j < 3; j++) {
            p = mode == 1 ? v[j] : v[j + 1];
            q = mode == 1 ? v[j + 1] : v[j];
            if (Lines_Cross16((s16 *)p, (s16 *)q, from, to, (s16 *)&at) != -1) {
                continue;
            }
            dx = p->vx - q->vx;
            dz = p->vz - q->vz;
            d = dx * dx + dz * dz;
            if (best < 0 || (mode == 1 ? best < d : d < best)) {
                *a = *p;
                *b = *q;
                best = d;
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Wall_FindEdge);
#endif
