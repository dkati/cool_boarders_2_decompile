typedef struct {
    u32 unused0;
    u16 pointCount;
    u16 lineCount;
    s32 points; /* offset */
    s32 lines; /* offset */
} ParkCourseFile;
extern u8 *g_WallPoints;
extern u8 *g_WallLines;
extern u16 g_WallPointCount;
extern u16 g_WallLineCount;

#ifdef NON_MATCHING
void Walls_Set(u8 *arg0, ParkCourseFile *h) {
    g_CoursePieces = (CoursePiece *)(arg0 + 8);
    if (h == NULL) { /* Trick Master has none; the original reads address 0 */
        g_WallPoints = NULL;
        g_WallLines = NULL;
        g_WallPointCount = 0;
        g_WallLineCount = 0;
        return;
    }
    g_WallPoints = (u8 *)h + h->points;
    g_WallPointCount = h->pointCount;
    g_WallLineCount = h->lineCount;
    g_WallLines = (u8 *)h + h->lines;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Walls_Set);
#endif
