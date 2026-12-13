/* for: tm */
typedef struct { s32 xy[6][2]; } AfterRunPlaces6;
extern u16 g_FrameCount;
extern TexCells2 g_ParkAfterRunItems;
extern TexCells6 g_ParkAfterRunPictures;
extern AfterRunPlaces6 g_ParkAfterRunPlaces;
extern TexCells11 g_ParkAfterRunGrades;
extern RECT g_ParkAfterRunDigits;
extern RgbBytes g_ParkAfterRunColour;
extern void *Number_DrawRight();
extern void *Park_DrawGradeBar();
extern void *ParkRecords_DrawTime(u_long *ot, void *p, s32 x, s32 y, s32 t);
extern void *Records_DrawArrows(u32 *ot, void *p, s32 x, s32 y, s32 w);
extern void *Draw_Sprite();
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* TM: draw the menu after a run: six pictures, the grade, tricks made and
   missed, the time and the grade's bar (filled up to fill) on the left, two
   menu items on the right */
void *AfterRun_Draw2(u_long *ot, void *p, s32 dx, s32 dy, s32 sel, s32 rank, s32 grade, s32 made, s32 missed,
                    s32 time, s32 fill) {
    TexCells2 items = g_ParkAfterRunItems;
    TexCells6 pics = g_ParkAfterRunPictures;
    AfterRunPlaces6 at = g_ParkAfterRunPlaces;
    TexCells11 grades = g_ParkAfterRunGrades;
    RECT digits = g_ParkAfterRunDigits;
    RgbBytes rgb = g_ParkAfterRunColour;
    TexCell *c;
    s32 i, w, y = 0x30;

    for (i = 0; i < 6; i++) {
        p = Draw_Sprite(ot, p, at.xy[i][0] + dx, at.xy[i][1], &pics.c[i], 0x80);
        p = Draw_TexturePage(ot, p, pics.c[i].tpage);
    }
    p = Draw_Sprite(ot, p, dx + 0x4A, 0x4C, &grades.c[grade], 0x80);
    p = Draw_TexturePage(ot, p, grades.c[grade].tpage);
    p = Number_DrawRight(ot, p, &digits, 0x7376, dx + 0x58, 0x6E, made, 4, &rgb);
    p = Number_DrawRight(ot, p, &digits, 0x7376, dx + 0x58, 0x82, missed, 4, &rgb);
    p = ParkRecords_DrawTime(ot, p, dx + 0x4A, 0x96, time);
    p = Park_DrawGradeBar(ot, p, dx, fill);
    for (i = 0; i < 2; i++) {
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
