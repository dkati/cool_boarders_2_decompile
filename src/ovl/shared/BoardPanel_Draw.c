typedef struct {
    s16 v[3][3];
} BoardStatTable;
extern BoardStatTable g_BoardStats;
extern void *BoardPanel_DrawBoard();
extern void *BoardPanel_DrawTitle();
extern void *BoardPanel_DrawName();
extern void *BoardPanel_DrawBar();
extern SPRT *BoardPanel_DrawLabels(u_long *ot, SPRT *p);

#ifdef NON_MATCHING
/* The board-stats panel for board kind: its frame, title and labels, then
   three bars (values from the table, growing with t), then a texture page
   for the next drawing */
void *BoardPanel_Draw(u_long *ot, void *p, void *picture, s32 kind, s32 t) {
    BoardStatTable tab = g_BoardStats;
    u8 col[3][8];
    RECT r;
    u16 i;
    s32 cap, v;
    DR_TPAGE *tp;

    col[0][0] = 0x40; col[0][4] = 0;
    col[0][1] = 0x7F; col[0][5] = 0;
    col[0][2] = 0x7F; col[0][6] = 0x7F;
    col[1][0] = 0x60; col[1][4] = 0;
    col[1][1] = 0x7F; col[1][5] = 0x7F;
    col[1][2] = 0x60; col[1][6] = 0;
    col[2][0] = 0xC0; col[2][4] = 0x7F;
    col[2][1] = 0x40; col[2][5] = 0;
    col[2][2] = 0x40; col[2][6] = 0;
    r.x = 0;
    r.w = 0;
    r.y = t * 0x30;
    p = BoardPanel_DrawBoard(ot, p, picture, &r, (s16)kind);
    p = BoardPanel_DrawTitle(ot, p);
    p = BoardPanel_DrawName(ot, p, kind);
    p = BoardPanel_DrawLabels(ot, p);
    cap = ((t & 0xFFFF) * 3) >> 1;
    for (i = 0; i < 3; i++) {
        v = tab.v[(s16)kind][i] * 9;
        p = BoardPanel_DrawBar(ot, p, 0xDC, (s16)(i * 0x2E + 0x70), (s16)(v < (cap & 0xFFFF) ? v : cap), col[i]);
    }
    tp = p;
    p = tp + 1;
    setlen(tp, 1);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        tp->code[0] = 0xE1001000 | (GetTPage(0, 1, 0x140, 0) & 0x27FF);
    } else {
        tp->code[0] = 0xE1000400 | (GetTPage(0, 1, 0x140, 0) & 0x9FF);
    }
    addPrim(ot, tp);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardPanel_Draw);
#endif
