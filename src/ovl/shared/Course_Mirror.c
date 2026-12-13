typedef struct {
    s32 header;
    s32 models, pieces, walls; /* pointers of 4 bytes */
} CourseFile;
extern void Model_Mirror();
extern void Course_MirrorPieces();
extern void Course_MirrorWalls();

/* Mirror a course left to right: its models, its pieces and its walls */
void Course_Mirror(CourseFile *m) {
    void *b = FROM32(void *, m->pieces);
    void *c = FROM32(void *, m->walls);

    Model_Mirror(FROM32(u8 *, m->models));
    Course_MirrorPieces(b);
    Course_MirrorWalls(c);
}
