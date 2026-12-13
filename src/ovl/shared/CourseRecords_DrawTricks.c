/* for: bp comb free main_sel mode_sel vs */
typedef struct { u8 c[2][4]; } S8008A50C_C;
typedef struct { TexCell c[2]; } S8008A50C_T;
extern S8008A50C_C g_TricksTableColumns;
extern S8008A50C_T g_TricksTableHeadings;
extern u8 g_CourseRecords[];        /* records: 0xC0 bytes per course */
extern u16 g_FrameCount;
extern void *Records_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Panel();
extern void *Records_DrawPoints(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);
extern void *Records_DrawText(u_long *ot, void *pk, s32 x, s32 y, char *text);

#ifdef NON_MATCHING
/* The best trick points of a course at (x, y): three rows, then the best single
   trick with its points and its name in one or two lines.
   open (0 to 0x100) unrolls the table; news (may be 0) says which lines are
   new records: they and the title flash, glow (0 to 255) brightens the frame
   of the new row. */
void *CourseRecords_DrawTricks(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 open, s32 *news, s32 glow) {
    S8008A50C_C cols = g_TricksTableColumns;
    S8008A50C_T t = g_TricksTableHeadings;
    u8 *rec = g_CourseRecords + course * 0xC0;
    u8 rgb[4];
    s32 two = rec[0x9E] != 0;
    s32 left = ((two + 4) * 0x16 + 4) * open / 256;
    s32 phase = 0x20 - (g_FrameCount & 0x1F);
    s32 i, k, hot;

    y += 0x3C;
    p = Draw_Sprite(ot, p, x + 0x18, y, &t.c[0], 0x80);
    p = Draw_TexturePage(ot, p, t.c[0].tpage);
    for (k = 0; k < 4; k++) {
        rgb[k] = cols.c[0][k];
    }
    if (news != 0 && (news[4] >= 0 || news[9] != 0)) {
        for (k = 0; k < 3; k++) {
            rgb[k] += (0xC8 - rgb[k]) * phase / 32;
        }
    }
    p = Draw_Panel(ot, p, x + 0x18, y, (s16)t.c[0].w, t.c[0].h, 3, rgb, 0x80, 0);
    y += 0x16;
    for (i = 0; i < 3; i++) {
        u8 *e = rec + 0x30 + i * 12;

        hot = news != 0 && i == news[4];
        p = Records_DrawRow(ot, p, x + 0x18, y, i, e, hot);
        p = Records_DrawPoints(ot, p, x + 0x3C, y, *(s32 *)e, hot, 2);
        for (k = 0; k < 4; k++) {
            rgb[k] = cols.c[0][k];
        }
        if (hot) {
            for (k = 0; k < 3; k++) {
                rgb[k] += (0xFF - rgb[k]) * glow / 255;
            }
        }
        p = Draw_Panel(ot, p, x + 0x18, y, 0x110, 0x10, 3, rgb, 0x80, 0);
        if (left == 0) {
            return p;
        }
        k = left < 0x16 ? left : 0x16;
        y += k;
        left -= k;
    }
    k = left < 4 ? left : 4;
    y += k;
    left -= k;
    p = Draw_Sprite(ot, p, x + 0x18, y, &t.c[1], 0x80);
    p = Draw_TexturePage(ot, p, t.c[1].tpage);
    p = Records_DrawPoints(ot, p, x + 0x78, y, *(s32 *)(rec + 0x78), news != 0 && news[9] != 0, 2);
    p = Draw_Panel(ot, p, x + 0x18, y, (s16)t.c[1].w + 0x38, t.c[1].h, 3, cols.c[1], 0x80, 0);
    for (i = 0; i < two + 1; i++) {
        k = left < 0x16 ? left : 0x16;
        y += k;
        left -= k;
        p = Records_DrawText(ot, p, x + 0x18, y, (char *)rec + 0x7C + i * 0x22);
        p = Draw_Panel(ot, p, x + 0x18, y, 0x110, 0x10, 3, cols.c[1], 0x80, 0);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, CourseRecords_DrawTricks);
#endif
