/* for: bp comb free main_sel mode_sel vs */
typedef struct { u8 c[1][4]; } S8008AB98_C;
typedef struct { TexCell c[1]; } S8008AB98_T;
extern S8008AB98_C g_TotalsTableColumns;
extern S8008AB98_T g_TotalsTableHeadings;
extern u8 g_CourseRecords[];        /* records: 0xC0 bytes per course */
extern u16 g_FrameCount;
extern void *Records_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Panel();
extern void *Records_DrawPoints(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);

#ifdef NON_MATCHING
/* The third table of a course at (x, y): three rows of points.
   open (0 to 0x100) unrolls the table; news (may be 0) says which lines are
   new records: they and the title flash, glow (0 to 255) brightens the frame
   of the new row. */
void *CourseRecords_DrawTotals(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 open, s32 *news, s32 glow) {
    S8008AB98_C cols = g_TotalsTableColumns;
    S8008AB98_T t = g_TotalsTableHeadings;
    u8 *rec = g_CourseRecords + course * 0xC0;
    u8 rgb[4];
    s32 left = 0x2C * open / 256;
    s32 phase = 0x20 - (g_FrameCount & 0x1F);
    s32 i, k, hot;

    y += 0x3C;
    p = Draw_Sprite(ot, p, x + 0x18, y, &t.c[0], 0x80);
    p = Draw_TexturePage(ot, p, t.c[0].tpage);
    for (k = 0; k < 4; k++) {
        rgb[k] = cols.c[0][k];
    }
    if (news != 0 && (news[5] >= 0)) {
        for (k = 0; k < 3; k++) {
            rgb[k] += (0xC8 - rgb[k]) * phase / 32;
        }
    }
    p = Draw_Panel(ot, p, x + 0x18, y, (s16)t.c[0].w, t.c[0].h, 3, rgb, 0x80, 0);
    y += 0x16;
    for (i = 0; i < 3; i++) {
        u8 *e = rec + 0x54 + i * 12;

        hot = news != 0 && i == news[5];
        p = Records_DrawRow(ot, p, x + 0x18, y, i, e, hot);
        p = Records_DrawPoints(ot, p, x + 0x3C, y, *(s32 *)e, hot, 1);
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
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, CourseRecords_DrawTotals);
#endif
