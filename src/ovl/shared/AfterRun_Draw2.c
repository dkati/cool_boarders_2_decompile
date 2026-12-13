/* for: hp omt */
typedef struct { TexCell c[3]; } S8008A470_I;
typedef struct { s32 xy[3][2]; } S8008A470_P;
extern u16 g_FrameCount;
extern S8008A470_I g_AfterRunItems2;
extern S8008A470_I g_AfterRunPictures2;
extern S8008A470_P g_AfterRunPlaces2;
#ifdef OVL_HP
#define RUN_POINTS HalfPipeRecords_DrawPoints
#else
#define RUN_POINTS Records_DrawPoints
#endif
extern void *RUN_POINTS(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);
extern void *Records_DrawArrows(u32 *ot, void *p, s32 x, s32 y, s32 w);
extern void *Draw_Sprite();
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* Draw the menu after a run: three pictures and the run's points on the
   left, moved by dx, and the menu items on the right, moved by dy, with the
   pointer at item sel (-1: none). The points glow for a first place. */
void *AfterRun_Draw2(u_long *ot, void *p, s32 dx, s32 dy, s32 sel, s32 rank, s32 v, u8 *name0, u8 *name1) {
    S8008A470_I items = g_AfterRunItems2;
    S8008A470_I pics = g_AfterRunPictures2;
    S8008A470_P at = g_AfterRunPlaces2;
    TexCell *c;
    s32 i, w, y = 0x30;

    for (i = 0; i < 3; i++) {
        p = Draw_Sprite(ot, p, at.xy[i][0] + dx, at.xy[i][1], &pics.c[i], 0x80);
        p = Draw_TexturePage(ot, p, pics.c[i].tpage);
    }
    p = RUN_POINTS(ot, p, dx + 0x90, 0x80, v, rank == 0, 0);
    for (i = 0; i < 3; i++) {
        c = &items.c[i];
        w = (s16)c->w;
        p = Draw_Sprite(ot, p, 0xF0, dy + y, c, 0x80);
        p = Draw_TexturePage(ot, p, c->tpage);
        if (i == sel) {
            p = Records_DrawArrows((u32 *)ot, p, w / 2 + 0xF0, y + c->h / 2 - 8, w + 0x16 - (g_FrameCount & 0xF) / 2);
        }
        y += c->h + 0x10;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, AfterRun_Draw2);
#endif
#undef RUN_POINTS
