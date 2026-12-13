/* for: bp hp omt sbc1 sbc2 tm */
extern s32 g_RailReach; /* ground tolerance */
extern s32 Rider_HitCourseEdge();

#ifdef NON_MATCHING
/* Did the rider move from state `old` to state `nw` through the ground?
   Finds the ground at the new spot (in old's triangle or a neighbour),
   then sets nw->overRail (-2 = above, -1 = through) and on landing runs
   Rider_HitCourseEdge. Returns its result, or -1 when the speed was cut. */
s32 Rider_CheckGround2(Rider *r, RiderStep *old, RiderStep *nw) {
    s32 *pos = nw->pos;
    s32 *opos = old->pos;
    RiderStep *q = &r->slide;
    s16 tri = old->piece;
    s32 oflag = old->overRail;
    s32 thick = r->width;
    s32 tol;
    s16 *nb = g_CoursePieces[tri].next;
    s32 res = 0, y, top, i;

    nw->overRail = 0;
    r->slide.pos[1] = 0x800;
    r->slide.piece = -1;
    r->slide.air = 2;
    r->slide.keys = 0;
    r->slide.pos[0] = 0;
    r->slide.pos[2] = 0;
    r->slide.height = 0;
    r->slide.slope = 0;
    r->slide.face = 0;
    r->slide.overRail = 0;
    tol = g_RailReach;
    y = Ground_Height((VECTOR *)pos, tri, q, 1);
    if (r->slide.piece < 0) {
        for (i = 0; i < 3; i++) {
            if (nb[i] >= 0) {
                y = Ground_Height((VECTOR *)pos, nb[i], q, 1);
                if (q->piece >= 0) {
                    break;
                }
            }
        }
        if (q->piece < 0) {
            return res;
        }
    }
    if (q->height >= nw->height) {
        nw->overRail = -2;
        return res;
    }
    top = pos[1];
    if (nw->height < top) {
        top = nw->height;
    }
    if (oflag == -2 || opos[1] < y) {
        q->slope = -1;
        nw->overRail = -2;
        return res;
    }
    if (y + tol >= top - thick) {
        if (old->overRail == 0) {
            return Rider_HitCourseEdge(r, opos, pos, tri, 1);
        }
        if (y + tol < opos[1] - thick) {
            res = -1;
            r->velocity[0] = 0;
            r->velocity[1] = 0;
            r->velocity[2] = 0;
        }
    }
    nw->overRail = -1;
    return res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_CheckGround2);
#endif
