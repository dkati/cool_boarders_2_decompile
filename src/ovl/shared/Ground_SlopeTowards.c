#ifdef NON_MATCHING
/* The slope of the ground under q in direction ang (-2048..2047) */
s32 Ground_SlopeTowards(RiderStep *q, s16 ang) {
    s32 nb = q->normal[1];
    s32 na = q->normal[0];
    s32 nc = q->normal[2];
    CoursePiece *t = &g_CoursePieces[q->piece];
    SVECTOR e;
    SVECTOR d;
    s32 b;
    s32 h0;
    s32 h1;

    memset(&d, 0, sizeof(d));
    d.vy = 0;
    d.vx = q->pos[0] - t->pos[0];
    d.vz = q->pos[2] - t->pos[2];
    e = d;
    b = nb;
    if (nb == 0) {
        b = 1;
    }
    h0 = (na * (q->corners[0].vx - e.vx) + b * q->corners[0].vy + nc * (q->corners[0].vz - e.vz)) / b;
    e.vx -= rsin(ang) * 256 >> 12;
    e.vz -= rcos(ang) * 256 >> 12;
    h1 = (na * (q->corners[0].vx - e.vx) + b * q->corners[0].vy + nc * (q->corners[0].vz - e.vz)) / b;
    return (ratan2(h1 - h0, 0x100) << 20) >> 20;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ground_SlopeTowards);
#endif
