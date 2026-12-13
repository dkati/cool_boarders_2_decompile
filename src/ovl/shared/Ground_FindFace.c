extern void PopMatrix(void);
extern void VectorNormal();

#ifdef NON_MATCHING
/* primitive code - 0x20: record size, then where its corners are. The
   corners of 0x3C should start at 0x16; the original has this too. */
static const u8 Ground_FindFaceIn[0x1E][4] = {
    { 0x10, 0x0A, 0x0C, 0x0E }, { 0x10, 0x08, 0x0A, 0x0C }, { 0 }, { 0 },
    { 0x18, 0x12, 0x14, 0x16 }, { 0x1C, 0x14, 0x16, 0x18 }, { 0 }, { 0 },
    { 0x14, 0x0A, 0x0C, 0x0E }, { 0x10, 0x08, 0x0A, 0x0C }, { 0 }, { 0 },
    { 0x20, 0x16, 0x18, 0x1A }, { 0x20, 0x18, 0x1A, 0x1C }, { 0 }, { 0 },
    { 0x14, 0x0A, 0x0E, 0x12 }, { 0x18, 0x10, 0x12, 0x14 }, { 0 }, { 0 },
    { 0x1C, 0x12, 0x16, 0x1A }, { 0x24, 0x1C, 0x1E, 0x20 }, { 0 }, { 0 },
    { 0x18, 0x0A, 0x0E, 0x12 }, { 0x1C, 0x14, 0x16, 0x18 }, { 0 }, { 0 },
    { 0x24, 0x12, 0x16, 0x1A }, { 0x2C, 0x24, 0x26, 0x28 },
};

/* Find the triangle (first three corners of a face) of ground model obj
   that is above or below `at`. Its corners go to q + 0x1C, the way it
   faces to q + 0x3C (0 if there is none). Returns the height at `at` in
   the upper and the face's number (-1 = none) in the lower half. */
s32 Ground_FindFace(ModelObject *obj, SVECTOR *at, u8 *q) {
    SVECTOR *verts = FROM32(SVECTOR *, obj->points);
    u8 *rec = FROM32(u8 *, obj->faces);
    u32 n = obj->faceCount;
    SVECTOR *v = (SVECTOR *)(q + 0x1C);
    s32 *out = (s32 *)(q + 0x3C);
    s32 num = -1, y = 0;
    s32 j, c, left, lo, hi, max, sh;
    s16 ax, ay, az, bx, by, bz;
    VECTOR nrm;
    u32 i, k;

    PushMatrix();
    for (i = 0; i < n; i++) {
        k = rec[3] - 0x20;
        if (k < 0x1E && Ground_FindFaceIn[k][0] != 0) {
            for (j = 0; j < 3; j++) {
                v[j] = verts[*(u16 *)(rec + Ground_FindFaceIn[k][j + 1])];
            }
            rec += Ground_FindFaceIn[k][0];
        }
        /* inside the triangle's rectangle? */
        lo = v[0].vx < v[1].vx ? v[0].vx : v[1].vx;
        hi = v[0].vx > v[1].vx ? v[0].vx : v[1].vx;
        if (at->vx < (lo < v[2].vx ? lo : v[2].vx) || at->vx > (hi > v[2].vx ? hi : v[2].vx)) {
            continue;
        }
        lo = v[0].vz < v[1].vz ? v[0].vz : v[1].vz;
        hi = v[0].vz > v[1].vz ? v[0].vz : v[1].vz;
        if (at->vz < (lo < v[2].vz ? lo : v[2].vz) || at->vz > (hi > v[2].vz ? hi : v[2].vz)) {
            continue;
        }
        /* on the inner side of every edge? */
        v[3] = v[0];
        left = 3;
        for (j = 0; j < 3; j++) {
            c = (s16)(at->vx - v[j].vx) * (s16)(v[j + 1].vz - v[j].vz)
                - (s16)(at->vz - v[j].vz) * (s16)(v[j + 1].vx - v[j].vx);
            if (c < 0 || (c == 0 && --left == 0)) {
                break;
            }
        }
        if (j == 3) {
            num = i;
            break;
        }
    }
    if (num == -1) {
        out[0] = out[1] = out[2] = out[3] = 0;
    } else {
        ax = v[1].vx - v[0].vx;
        ay = v[1].vy - v[0].vy;
        az = v[1].vz - v[0].vz;
        bx = v[2].vx - v[1].vx;
        by = v[2].vy - v[1].vy;
        bz = v[2].vz - v[1].vz;
        nrm.vx = ay * bz - az * by;
        nrm.vy = az * bx - ax * bz;
        nrm.vz = ax * by - ay * bx;
        max = nrm.vx < 0 ? -nrm.vx : nrm.vx;
        c = nrm.vy < 0 ? -nrm.vy : nrm.vy;
        max = c > max ? c : max;
        c = nrm.vz < 0 ? -nrm.vz : nrm.vz;
        max = c > max ? c : max;
        for (sh = 0, max >>= 14; max > 0; max >>= 1) {
            sh++;
        }
        nrm.vx >>= sh;
        nrm.vy >>= sh;
        nrm.vz >>= sh;
        VectorNormal(&nrm, &nrm);
        out[0] = nrm.vx;
        out[1] = nrm.vy;
        out[2] = nrm.vz;
        c = nrm.vy != 0 ? nrm.vy : 1;
        y = (nrm.vx * (v[0].vx - at->vx) + c * v[0].vy + nrm.vz * (v[0].vz - at->vz)) / c;
    }
    if (y > 0x7FFF) {
        y = 0x7FFF;
    } else if (y < -0x8000) {
        y = -0x8000;
    }
    PopMatrix();
    return (y << 16) | (num & 0xFFFF);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ground_FindFace);
#endif
