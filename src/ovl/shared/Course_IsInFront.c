typedef struct {
    s32 x, y, z;
} Point3;
typedef struct {
    u8 pad0[0x14];
    Point3 pos;
} PieceCoord;

#ifdef NON_MATCHING
/* Is a piece in view? Whether p (or the origin) and o->pos are on the same side of the plane
   through n with normal n: -1 yes, 0 no */
s32 Course_IsInFront(Point3 *p, PieceCoord *o, Point3 *n) {
    s32 d[3];
    s32 x, y, z;
    s32 k;
    s32 a;
    s32 b;

    if (p != NULL) {
        x = p->x;
        y = p->y;
        z = p->z;
    } else {
        x = 0;
        y = 0;
        z = 0;
    }
    d[0] = x - n->x;
    d[1] = y - n->y;
    d[2] = z - n->z;
    k = -(d[0] * n->x + d[1] * n->y + d[2] * n->z);
    a = x * n->x + y * n->y + z * n->z + k;
    b = o->pos.x * n->x + o->pos.y * n->y + o->pos.z * n->z + k;
    if (a > 0 && b >= 0) {
        return -1;
    }
    if (a < 0 && b <= 0) {
        return -1;
    }
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_IsInFront);
#endif
