/* for: bp comb free hp omt sbc1 sbc2 vs */
extern s32 g_PiecesDrawnCount;
#ifdef OVL_SBC2
extern u8 g_RacerInPlace; /* the last of 8 bytes */
#endif
extern void *g_PiecesDrawn;
extern s32 g_MainPiece;
extern s32 g_PiecesAhead;
extern void Course_DrawPiece();
extern void GsSetLightMatrix();

#ifdef NON_MATCHING
/* Draw the course around piece idx: the ones next to it, then from it on
   g_PiecesAhead pieces far */
void Course_Draw(DrawTable *ot, Camera *cam, s32 *off, s32 near, s32 idx) {
    CoursePiece *t;
    s32 i;

#ifdef OVL_SBC2
    for (i = 7; i >= 0; i--) {
        AROUND(&g_RacerInPlace)[i - 7] = 0x80;
    }
#endif
    g_PiecesDrawnCount = 0;
#ifndef PORT /* port_pieces_drawn: only the first g_PiecesDrawnCount count */
    for (i = 19; i >= 0; i--) {
        ((s32 *)g_PiecesDrawn)[i] = -1;
    }
#endif
    GsSetLightMatrix(&g_IdentityMatrix);
    g_MainPiece = -1;
    for (i = 0; i < 3; i++) {
        t = &g_CoursePieces[idx];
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
