typedef struct {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    s32 unk8; /* offset */
    s32 unkC; /* offset */
} S80070C78;
extern u8 *g_WallPoints;
extern u8 *g_WallLines;
extern u16 g_WallPointCount;
extern u16 g_WallLineCount;
extern u8 *g_CoursePieces;

#ifdef NON_MATCHING
void Walls_Set(u8 *arg0, S80070C78 *h) {
    g_CoursePieces = arg0 + 8;
    if (h == NULL) { /* Trick Master has none; the original reads address 0 */
        g_WallPoints = NULL;
        g_WallLines = NULL;
        g_WallPointCount = 0;
        g_WallLineCount = 0;
        return;
    }
    g_WallPoints = (u8 *)h + h->unk8;
    g_WallPointCount = h->unk4;
    g_WallLineCount = h->unk6;
    g_WallLines = (u8 *)h + h->unkC;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Walls_Set);
#endif
