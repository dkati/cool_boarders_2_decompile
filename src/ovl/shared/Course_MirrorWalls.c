typedef struct {
    u16 pad0[2];
    s16 count;
    u16 pad6;
    u32 offset; /* of count points of 8 bytes: s32 x, z */
} CourseWalls;

#ifdef NON_MATCHING
/* Turn round the x of every point of the walls */
void Course_MirrorWalls(CourseWalls *t) {
    s16 n = t->count;
    s16 i;
    s32 *p;

    if (n > 0) {
        p = (s32 *)t + (t->offset >> 2);
        for (i = 0; i < n; i++) {
            *p = -*p;
            p += 2; /* the next point: 8 bytes on */
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_MirrorWalls);
#endif
