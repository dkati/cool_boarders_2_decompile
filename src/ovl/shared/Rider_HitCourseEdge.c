extern u8 *g_CoursePieces;
extern s32 Wall_FindEdge();
extern void Rider_Bounce();
extern void Rider_SlideAlong();
typedef struct { s16 x, y, z, w; } S8006F13C_SV;

#ifdef NON_MATCHING
/* Make the rider r hit the wall he would cross going from a to b. Looks in
   triangle idx and its three neighbours: kind 0 = course edges (the last
   hit counts), 1 = things on the course (the first one). Pushes the rider
   along the wall, depending on the wall type (RIDER_ZONE / RIDER_ZONE2, left there
   by Wall_FindEdge), and returns that type, 0 for no hit. */
s32 Rider_HitCourseEdge(u8 *r, s32 *a, s32 *b, s32 idx, s32 kind) {
    s32 tri[4];
    S8006F13C_SV from[2]; /* a and b, relative to the triangle's corner */
    S8006F13C_SV w0[4], w1[4], move, wall;
    s32 best = -1, hit = -1, type = 0;
    s32 i, d, *list;
    u8 *t = g_CoursePieces + idx * 0x38;

    tri[0] = idx;
    tri[1] = *(s16 *)(t + 0xC);
    tri[2] = *(s16 *)(t + 0xE);
    tri[3] = *(s16 *)(t + 0x10);
    for (i = 0; i < 4; i++) {
        if (tri[i] < 0) {
            continue;
        }
        t = (g_CoursePieces + tri[i] * 0x38);
        from[0].x = a[0] - *(s32 *)t;
        from[0].y = a[1] - *(s32 *)(t + 4);
        from[0].z = a[2] - *(s32 *)(t + 8);
        from[1].x = b[0] - *(s32 *)t;
        from[1].y = b[1] - *(s32 *)(t + 4);
        from[1].z = b[2] - *(s32 *)(t + 8);
        if (kind == 0) {
            list = *(s32 **)(t + 0x20);
            d = Wall_FindEdge(FROM32(u8 *, list[2]), &from[0], &from[1], &w0[i], &w1[i], 1);
            if (d >= 0 && best < d) {
                best = d;
                hit = i;
            }
            type = *(s16 *)(r + RIDER_ZONE);
        } else if (kind == 1) {
            list = *(s32 **)(t + 0x2C);
            if (list != NULL && list[2] != 0) {
                d = Wall_FindEdge(FROM32(u8 *, list[2]), &from[0], &from[1], &w0[i], &w1[i], 0);
                if (d >= 0 && (best < 0 || d < best)) {
                    best = d;
                    hit = i;
                }
                type = *(s16 *)(r + RIDER_ZONE2);
            }
        }
    }
    if (hit < 0) {
        return 0;
    }
    move.x = b[0] - a[0];
    move.y = b[1] - a[1];
    move.z = b[2] - a[2];
    wall.x = w1[hit].x - w0[hit].x;
    wall.y = w1[hit].y - w0[hit].y;
    wall.z = w1[hit].z - w0[hit].z;
    if (type == 6 || type == 0x1E || type == 0x4C) {
        Rider_SlideAlong(r, &move, &wall, type);
    } else {
        Rider_Bounce(r, &move, &wall, type);
    }
    return type;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_HitCourseEdge);
#endif
