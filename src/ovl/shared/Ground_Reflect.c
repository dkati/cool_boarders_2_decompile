extern u8 *g_CoursePieces;
extern void Ground_NearestPoint();

#ifdef NON_MATCHING
/* Mirror direction d in the plane of q's triangle */
void Ground_Reflect(u8 *q, SVECTOR *d, SVECTOR *out) {
    s32 *part = (s32 *)(g_CoursePieces + *(s16 *)(q + 0x14) * 0x38);
    SVECTOR *v = (SVECTOR *)(q + 0x1C);
    s32 tmp[0x58 / 4];
    s32 i, x, y, z;
    VECTOR near;

    for (i = 0; i < 0x58 / 4; i++) {
        tmp[i] = ((s32 *)q)[i];
    }
    x = v->vx + part[0];
    y = v->vy + part[1];
    z = v->vz + part[2];
    tmp[1] = x + d->vx;
    tmp[2] = y + d->vy;
    tmp[3] = z + d->vz;
    Ground_NearestPoint((u8 *)tmp, &near);
    out->vx = (near.vx - x) * 2 - d->vx;
    out->vy = (near.vy - y) * 2 - d->vy;
    out->vz = (near.vz - z) * 2 - d->vz;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ground_Reflect);
#endif
