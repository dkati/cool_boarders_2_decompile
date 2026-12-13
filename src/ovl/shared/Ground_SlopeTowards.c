typedef struct S800702F4 {
    s32 unk0;
    s32 x, y, z;      /* 0x4 */
    s32 unk10;
    s16 idx;          /* 0x14 */
    s16 unk16;
    u8 pad18[4];
    s16 px, py, pz;   /* 0x1C, a point on the plane */
    u8 pad22[0x1A];
    s32 na, nb, nc;   /* 0x3C, the plane's normal */
} S800702F4;
typedef struct {
    s32 x, y, z;
} S800702F4_T;
extern s32 g_CoursePieces;

#ifdef NON_MATCHING
/* The slope of the ground under q in direction ang (-2048..2047) */
s32 Ground_SlopeTowards(S800702F4 *q, s16 ang) {
    s32 nb = q->nb;
    s32 na = q->na;
    s32 nc = q->nc;
    S800702F4_T *t = (S800702F4_T *)(g_CoursePieces + q->idx * 0x38);
    SVECTOR e;
    SVECTOR d;
    s32 b;
    s32 h0;
    s32 h1;

    memset(&d, 0, sizeof(d));
    d.vy = 0;
    d.vx = q->x - t->x;
    d.vz = q->z - t->z;
    e = d;
    b = nb;
    if (nb == 0) {
        b = 1;
    }
    h0 = (na * (q->px - e.vx) + b * q->py + nc * (q->pz - e.vz)) / b;
    e.vx -= rsin(ang) * 256 >> 12;
    e.vz -= rcos(ang) * 256 >> 12;
    h1 = (na * (q->px - e.vx) + b * q->py + nc * (q->pz - e.vz)) / b;
    return (ratan2(h1 - h0, 0x100) << 20) >> 20;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ground_SlopeTowards);
#endif
