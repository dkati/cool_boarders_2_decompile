#ifdef NON_MATCHING
/* Whether a point is inside the box min..max */
static s32 s_comb_800956FC_in(SVECTOR *p, SVECTOR *max, SVECTOR *min) {
    return p->vx >= min->vx && p->vx <= max->vx && p->vy >= min->vy && p->vy <= max->vy && p->vz >= min->vz
           && p->vz <= max->vz;
}

/* Where the line p0 - p1 goes through a plane that its ends are d0 and d1
   away from: -1 and the point in out, or 0 if it does not, or only outside
   the box min..max (NULL = no limit) */
s32 Line_CrossPlane(SVECTOR *p0, SVECTOR *p1, s32 d0, s32 d1, SVECTOR *max, SVECTOR *min, SVECTOR *out) {
    static SVECTOR most = { 0x7FFF, 0x7FFF, 0x7FFF, 0 };
    static SVECTOR least = { -0x8000, -0x8000, -0x8000, 0 };
    SVECTOR *p;
    s32 sum;

    if ((d0 > 0 && d1 > 0) || (d0 < 0 && d1 < 0)) {
        return 0;
    }
    if (max == NULL) {
        max = &most;
    }
    if (min == NULL) {
        min = &least;
    }
    if (d0 == 0 || d1 == 0) {
        p = d1 == 0 ? p1 : p0;
        if (!s_comb_800956FC_in(p, max, min)) {
            return 0;
        }
        out->vx = p->vx;
        out->vy = p->vy;
        out->vz = p->vz;
        return -1;
    }
    d0 = d0 < 0 ? -d0 : d0;
    d1 = d1 < 0 ? -d1 : d1;
    while ((d0 > 0xFFFF || d1 > 0xFFFF) && d0 > 0x100 && d1 > 0x100) {
        d0 >>= 8;
        d1 >>= 8;
    }
    sum = d0 + d1;
    d0 = (s32)((u32)d0 << 12) / sum;
    d1 = (s32)((u32)d1 << 12) / sum;
    if (d0 <= 0) {
        d0 = 1;
    }
    if (d1 <= 0) {
        d1 = 1;
    }
    out->vx = (d1 * p0->vx >> 12) + (d0 * p1->vx >> 12);
    out->vy = (d1 * p0->vy >> 12) + (d0 * p1->vy >> 12);
    out->vz = (d1 * p0->vz >> 12) + (d0 * p1->vz >> 12);
    return s_comb_800956FC_in(out, max, min) ? -1 : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Line_CrossPlane);
#endif
