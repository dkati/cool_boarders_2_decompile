/* for: bp comb free hp omt sbc1 sbc2 vs */
typedef struct {
    u8 pad0[0xC];
    s16 next[3];
} CoursePiece;
extern s32 g_PiecesDrawnCount;
#ifdef OVL_SBC2
extern u8 g_RacerInPlace; /* the last of 8 bytes */
#endif
extern void *g_PiecesDrawn;
extern s32 g_MainPiece;
extern u8 *g_CoursePieces;
extern s32 g_PiecesAhead;
extern void Course_DrawPiece();
extern void GsSetLightMatrix();

#ifdef NON_MATCHING
/* Draw the course around piece idx: the ones next to it, then from it on
   g_PiecesAhead pieces far */
void Course_Draw(u8 *ot, Camera *cam, s32 *off, s32 near, s32 idx) {
    CoursePiece *t;
    s32 i;

#ifdef OVL_SBC2
    for (i = 7; i >= 0; i--) {
        (&g_RacerInPlace)[i - 7] = 0x80;
    }
#endif
    g_PiecesDrawnCount = 0;
    for (i = 19; i >= 0; i--) {
        ((s32 *)g_PiecesDrawn)[i] = -1;
    }
    GsSetLightMatrix(&g_IdentityMatrix);
    g_MainPiece = -1;
    for (i = 0; i < 3; i++) {
        t = (CoursePiece *)(g_CoursePieces + idx * 0x38);
        if (t->next[i] >= 0) {
            Course_DrawPiece(ot, cam, off, t->next[i], -1, 0, 1, 0, 0);
        }
    }
    g_MainPiece = idx;
    Course_DrawPiece(ot, cam, off, idx, -1, 0, g_PiecesAhead, near, 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_Draw);
#endif
