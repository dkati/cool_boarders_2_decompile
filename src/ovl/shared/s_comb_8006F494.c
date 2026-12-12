extern s32 s_comb_800725EC(s16 *a, s16 *b, s16 *c, s16 *d, s16 *at);

#ifdef NON_MATCHING
/* Of the edges (first three corners) of a wall model's faces that the line
   from -> to crosses, find one and give its ends in a and b: mode 1 the
   longest, else the shortest (ends the other way round). Returns its
   length squared, -1 if no edge is crossed. */
s32 s_comb_8006F494(u8 *obj, s16 *from, s16 *to, SVECTOR *a, SVECTOR *b, s32 mode) {
    /* primitive code - 0x20: record size, then where its corners are. The
       corners of 0x3C should start at 0x16; the original has this too. */
    static const u8 tbl[0x1E][4] = {
        { 0x10, 0x0A, 0x0C, 0x0E }, { 0x10, 0x08, 0x0A, 0x0C }, { 0 }, { 0 },
        { 0x18, 0x12, 0x14, 0x16 }, { 0x1C, 0x14, 0x16, 0x18 }, { 0 }, { 0 },
        { 0x14, 0x0A, 0x0C, 0x0E }, { 0x10, 0x08, 0x0A, 0x0C }, { 0 }, { 0 },
        { 0x20, 0x16, 0x18, 0x1A }, { 0x20, 0x18, 0x1A, 0x1C }, { 0 }, { 0 },
        { 0x14, 0x0A, 0x0E, 0x12 }, { 0x18, 0x10, 0x12, 0x14 }, { 0 }, { 0 },
        { 0x1C, 0x12, 0x16, 0x1A }, { 0x24, 0x1C, 0x1E, 0x20 }, { 0 }, { 0 },
        { 0x18, 0x0A, 0x0E, 0x12 }, { 0x1C, 0x14, 0x16, 0x18 }, { 0 }, { 0 },
        { 0x24, 0x12, 0x16, 0x1A }, { 0x2C, 0x24, 0x26, 0x28 },
    };
    SVECTOR *verts = *(SVECTOR **)obj;
    u8 *rec = *(u8 **)(obj + 0x10);
    u32 n = *(u32 *)(obj + 0x14);
    SVECTOR at;
    SVECTOR *v[4], *p, *q;
    s32 best = -1;
    s32 j, dx, dz, d;
    u32 i, k;

    for (i = 0; i < n; i++) {
        k = rec[3] - 0x20;
        if (k < 0x1E && tbl[k][0] != 0) {
            for (j = 0; j < 3; j++) {
                v[j] = &verts[*(u16 *)(rec + tbl[k][j + 1])];
            }
            rec += tbl[k][0];
        }
        v[3] = v[0];
        for (j = 0; j < 3; j++) {
            p = mode == 1 ? v[j] : v[j + 1];
            q = mode == 1 ? v[j + 1] : v[j];
            if (s_comb_800725EC((s16 *)p, (s16 *)q, from, to, (s16 *)&at) != -1) {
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
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006F494);
#endif
