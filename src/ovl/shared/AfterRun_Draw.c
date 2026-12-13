/* for: bp comb free vs */
typedef struct { TexCell c[9]; } S8008D5B0_T;
typedef struct { s32 xy[5][2]; } S8008D5B0_P;
extern u16 g_FrameCount;
extern S8008D5B0_T g_AfterRunPictures;
extern S8008D5B0_P g_AfterRunPlaces;
extern void *Records_DrawTime(u_long *ot, SPRT *p, s32 x, s32 y, s32 t, s32 flash);
extern void *Records_DrawArrows(u32 *ot, void *p, s32 x, s32 y, s32 w);
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Records_DrawPoints(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);

#ifdef NON_MATCHING
/* Draw the menu after a race: pictures and the run's time and two results on
   the left, moved by dx, the items on the right, moved by dy, with the pointer
   at item sel (-1: none). run = {time, points, third result, their places};
   first places glow. Item 1 only appears when full. */
void *AfterRun_Draw(u_long *ot, void *p, s32 dx, s32 dy, s32 sel, s32 *run, s32 full) {
    S8008D5B0_T t = g_AfterRunPictures;      /* four items, five pictures */
    S8008D5B0_P at = g_AfterRunPlaces;
    TexCell *c;
    s32 i, w, y = 0x30;

    for (i = 0; i < 5; i++) {
        p = Draw_Sprite(ot, p, at.xy[i][0] + dx, at.xy[i][1], &t.c[4 + i], 0x80);
        p = Draw_TexturePage(ot, p, t.c[5].tpage);
    }
    p = Records_DrawTime(ot, p, dx + 0x80, 0x60, run[0], run[3] == 0);
    p = Records_DrawPoints(ot, p, dx + 0x88, 0x80, run[1], run[4] == 0, 2);
    p = Records_DrawPoints(ot, p, dx + 0x88, 0xA0, run[2], run[5] == 0, 1);
    for (i = 0; i < 4; i++) {
        if (i == 1 && full == 0) {
            continue;
        }
        c = &t.c[i];
        p = Draw_Sprite(ot, p, 0xF0, dy + y, c, 0x80);
        p = Draw_TexturePage(ot, p, c->tpage);
        if (i == sel) {
            w = (s16)c->w;
            p = Records_DrawArrows((u32 *)ot, p, w / 2 + 0xF0, y + c->h / 2 - 8, w + 0x16 - (g_FrameCount & 0xF) / 2);
        }
        y += c->h + 0x10;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, AfterRun_Draw);
#endif
