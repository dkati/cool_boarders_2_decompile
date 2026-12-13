typedef struct {
    s32 header;
    void *models, *pieces, *walls;
} CourseFile;
extern void Model_Mirror();
extern void Course_MirrorPieces();
extern void Course_MirrorWalls();

/* Mirror a course left to right: its models, its pieces and its walls */
void Course_Mirror(CourseFile *m) {
    void *b = m->pieces;
    void *c = m->walls;

    Model_Mirror(m->models);
    Course_MirrorPieces(b);
    Course_MirrorWalls(c);
}
