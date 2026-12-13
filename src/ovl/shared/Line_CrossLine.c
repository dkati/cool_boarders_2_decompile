extern s32 Line_CrossPlane();

#ifdef NON_MATCHING
/* Where p0 and p1 are against the line a-b (and the line's box) */
void Line_CrossLine(SVECTOR *p0, SVECTOR *p1, SVECTOR *a, SVECTOR *b, SVECTOR *at) {
    SVECTOR mx;
    SVECTOR mn;
    s32 dz;
    s32 dx;
    s32 k;

    mx.vx = b->vx;
    mx.vy = 0;
    mx.vz = b->vz;
    mn.vx = b->vx;
    mn.vy = 0;
    mn.vz = b->vz;
    if (mx.vx < a->vx) {
        mx.vx = a->vx;
    }
    if (a->vx < mn.vx) {
        mn.vx = a->vx;
    }
    if (mx.vz < a->vz) {
        mx.vz = a->vz;
    }
    if (a->vz < mn.vz) {
        mn.vz = a->vz;
    }
    dz = b->vz - a->vz;
    dx = a->vx - b->vx;
    k = -(dz * a->vx + dx * a->vz);
    Line_CrossPlane(p0, p1, dz * p0->vx + dx * p0->vz + k, dz * p1->vx + dx * p1->vz + k, &mx, &mn, at);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Line_CrossLine);
#endif
