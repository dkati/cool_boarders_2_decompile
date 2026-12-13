typedef struct {
    u16 pad0[2];
    u16 count;
    u16 pad6;
    CoursePiece e[1]; /* count entries of 0x38 bytes */
} CourseHead;

#ifdef NON_MATCHING
/* Turn round the x of every piece of the course */
void Course_MirrorPieces(CourseHead *t) {
    s32 *p = t->e[0].pos;
    s16 i;

    for (i = 0; i < t->count; i++) {
        *p = -*p;
        p += sizeof(CoursePiece) / 4;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_MirrorPieces);
#endif
