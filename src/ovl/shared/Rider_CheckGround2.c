/* for: bp hp omt sbc1 sbc2 tm */
extern u8 *g_CoursePieces;
extern s32 g_RailReach; /* ground tolerance */
extern s32 Ground_Height();
extern s32 Rider_HitCourseEdge();

#ifdef NON_MATCHING
/* Did the rider move from state `old` to state `nw` through the ground?
   Finds the ground at the new spot (in old's triangle or a neighbour),
   then sets nw->0x50 (-2 = above, -1 = through) and on landing runs
   Rider_HitCourseEdge. Returns its result, or -1 when the speed was cut. */
s32 Rider_CheckGround2(u8 *r, u8 *old, u8 *nw) {
    s32 *pos = (s32 *)(nw + 4);
    s32 *opos = (s32 *)(old + 4);
    u8 *q = r + 0x130;
    s16 tri = *(s16 *)(old + 0x14);
    s32 oflag = *(s32 *)(old + 0x50);
    s32 thick = *(s32 *)(r + RIDER_WIDTH);
    s32 tol;
    s16 *nb = (s16 *)(g_CoursePieces + tri * 0x38 + 0xC);
    s32 res = 0, y, top, i;

    *(s32 *)(nw + 0x50) = 0;
    *(s32 *)(r + 0x138) = 0x800;
    *(s16 *)(r + 0x144) = -1;
    *(s16 *)(r + 0x146) = 2;
    *(s32 *)(r + 0x130) = 0;
    *(s32 *)(r + 0x134) = 0;
    *(s32 *)(r + 0x13C) = 0;
    *(s32 *)(r + 0x17C) = 0;
    *(s32 *)(r + 0x148) = 0;
    *(s32 *)(r + 0x184) = 0;
    *(s32 *)(r + 0x180) = 0;
    tol = g_RailReach;
    y = Ground_Height(pos, tri, q, 1);
    if (*(s16 *)(r + 0x144) < 0) {
        for (i = 0; i < 3; i++) {
            if (nb[i] >= 0) {
                y = Ground_Height(pos, nb[i], q, 1);
                if (*(s16 *)(q + 0x14) >= 0) {
                    break;
                }
            }
        }
        if (*(s16 *)(q + 0x14) < 0) {
            return res;
        }
    }
    if (*(s32 *)(q + 0x4C) >= *(s32 *)(nw + 0x4C)) {
        *(s32 *)(nw + 0x50) = -2;
        return res;
    }
    top = pos[1];
    if (*(s32 *)(nw + 0x4C) < top) {
        top = *(s32 *)(nw + 0x4C);
    }
    if (oflag == -2 || opos[1] < y) {
        *(s32 *)(q + 0x18) = -1;
        *(s32 *)(nw + 0x50) = -2;
        return res;
    }
    if (y + tol >= top - thick) {
        if (*(s32 *)(old + 0x50) == 0) {
            return Rider_HitCourseEdge(r, opos, pos, tri, 1);
        }
        if (y + tol < opos[1] - thick) {
            res = -1;
            *(s32 *)(r + RIDER_VELOCITY) = 0;
            *(s32 *)(r + RIDER_VELOCITY + 4) = 0;
            *(s32 *)(r + RIDER_VELOCITY + 8) = 0;
        }
    }
    *(s32 *)(nw + 0x50) = -1;
    return res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_CheckGround2);
#endif
