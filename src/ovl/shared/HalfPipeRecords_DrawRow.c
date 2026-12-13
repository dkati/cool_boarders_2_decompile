/* for: main_sel mode_sel */
#if defined(OVL_MAIN_SEL)
#define LET_V 0x80
#define LET_CLUT 0x7474
#define LET_PAGE 0x1C
#elif defined(OVL_MODE_SEL)
#define LET_V 0
#define LET_CLUT 0x73F1
#define LET_PAGE 8
#else
#define LET_V 0
#define LET_CLUT 0x73F1
#define LET_PAGE 0x17
#endif
typedef struct { TexCell c[3]; } S8007926C_P;
typedef struct { u8 w[7][4]; } S8007926C_B;   /* u, v, palette */
typedef struct { u16 h[7]; } S8007926C_G;
typedef struct { TexCell c[12]; } S8007926C_K;
extern S8007926C_P sd_main_sel_8007AB30;
extern S8007926C_B sd_main_sel_8007AB50;
extern S8007926C_G sd_main_sel_8007AB6C;
extern S8007926C_K sd_main_sel_8007AB7C;
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Sprite16();

#ifdef NON_MATCHING
/* One row of a ranking: the place, the name (4 letters), the board and, for
   the first five boards, its kind. e = {points, name, board, kind} */
void *HalfPipeRecords_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel) {
    S8007926C_P places = sd_main_sel_8007AB30;
    S8007926C_B boards = sd_main_sel_8007AB50;
    S8007926C_G pages = sd_main_sel_8007AB6C;
    S8007926C_K kinds = sd_main_sel_8007AB7C;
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
    p = Draw_Sprite16(ot, p, x + 0xA2, y, &boards.w[e[8]], 0x80);
    p = Draw_TexturePage(ot, p, pages.h[e[8]]);
    if (e[8] < 5) {
        k = &kinds.c[e[9]];
        p = Draw_Sprite(ot, p, x + 0xB6, y - 3, k, 0x80);
        p = Draw_TexturePage(ot, p, k->tpage);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, HalfPipeRecords_DrawRow);
#endif
#undef LET_V
#undef LET_CLUT
#undef LET_PAGE
