/* for: bp comb free hp main_sel mode_sel omt vs */
#if defined(OVL_MAIN_SEL)
#define LET_V 0x80
#define LET_CLUT 0x7474
#define LET_PAGE 0x1C
#define LET_MENU 1
#elif defined(OVL_MODE_SEL)
#define LET_V 0
#define LET_CLUT 0x73F1
#define LET_PAGE 8
#define LET_MENU 2
#else
#define LET_V 0
#define LET_CLUT 0x73F1
#define LET_PAGE 0x17
#define LET_MENU 0
#endif
extern TexCells3 g_RecordRowPlaces;
extern RowBoardCells g_RecordRowBoards;
extern RowBoardPages g_RecordRowPages;
extern TexCells12 g_RecordRowKinds;
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Sprite16();

#ifdef PORT /* port/rivals.c: the face of a rival who made the record */
s32 port_rival_face(const u8 *unused, s32 menu, u8 *uv, u16 *page);
#endif

#ifdef NON_MATCHING
/* One row of a ranking: the place, the name (4 letters), the board and, for
   the first five boards, its kind. e = {points, name, board, kind} */
void *Records_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel) {
    TexCells3 places = g_RecordRowPlaces;
    RowBoardCells boards = g_RecordRowBoards;
    RowBoardPages pages = g_RecordRowPages;
    TexCells12 kinds = g_RecordRowKinds;
    SPRT_16 *s;
    TexCell *k;
    s32 i;
    u8 c;

    p = Draw_Sprite(ot, p, x, y, &places.c[place], 0x80);
    p = Draw_TexturePage(ot, p, places.c[place].tpage);
    for (i = 0; i < 4; i++) {
        s = p;
        c = (e + 4)[i] - 0x30;
        setlen(s, 3);
        setcode(s, 0x7C);
        s->x0 = x + 0x60 + i * 0x10;
        s->y0 = y;
        s->u0 = (c & 0xF) * 0x10;
        s->v0 = (c & 0xF0) - LET_V;
        s->clut = LET_CLUT;
        s->r0 = s->g0 = s->b0 = 0x80;
        addPrim(ot, s);
        p = s + 1;
    }
    p = Draw_TexturePage(ot, p, LET_PAGE);
#ifdef PORT
    port_rival_face(e + 10, LET_MENU, boards.w[e[8]], &pages.h[e[8]]);
#endif
    p = Draw_Sprite16(ot, p, x + 0xA2, y, &boards.w[e[8]], 0x80);
    p = Draw_TexturePage(ot, p, pages.h[e[8]]);
#ifdef PORT /* Gray and Snowman too, with the kinds they have in the competition (port_guest_board) */
    if (e[8] < 7 && (e[8] >= 5 || e[9] < 12)) {
        k = &kinds.c[e[8] == 5 ? 3 : e[8] == 6 ? 11 : e[9]];
#else
    if (e[8] < 5) {
        k = &kinds.c[e[9]];
#endif
        p = Draw_Sprite(ot, p, x + 0xB6, y - 3, k, 0x80);
        p = Draw_TexturePage(ot, p, k->tpage);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Records_DrawRow);
#endif
#undef LET_V
#undef LET_CLUT
#undef LET_PAGE
#undef LET_MENU
