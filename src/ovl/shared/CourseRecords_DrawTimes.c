/* for: bp comb free main_sel mode_sel vs */
typedef struct { u8 c[2][4]; } S80089EB0_C;
typedef struct { TexCell c[2]; } S80089EB0_T;
extern S80089EB0_C g_TimesTableColumns;
extern S80089EB0_T g_TimesTableHeadings;
extern u8 g_CourseRecords[];        /* records: 0xC0 bytes per course */
extern u16 g_FrameCount;
extern void *Records_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Panel();
extern char g_SectionLabel[]; /* "?1": which section */
extern void *Records_DrawTime(u_long *ot, SPRT *p, s32 x, s32 y, s32 t, s32 flash);
extern void *Records_DrawText(u_long *ot, void *pk, s32 x, s32 y, char *text);

#ifdef NON_MATCHING
/* The best times of a course at (x, y): three rows, then the best time of each
   of the three sections in one line.
   open (0 to 0x100) unrolls the table; news (may be 0) says which lines are
   new records: they and the title flash, glow (0 to 255) brightens the frame
   of the new row. */
void *CourseRecords_DrawTimes(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 open, s32 *news, s32 glow) {
    S80089EB0_C cols = g_TimesTableColumns;
    S80089EB0_T t = g_TimesTableHeadings;
    u8 *rec = g_CourseRecords + course * 0xC0;
    u8 rgb[4];
    s32 left = 0x5C * open / 256;
    s32 phase = 0x20 - (g_FrameCount & 0x1F);
    s32 i, k, hot;

    y += 0x3C;
    p = Draw_Sprite(ot, p, x + 0x18, y, &t.c[0], 0x80);
    p = Draw_TexturePage(ot, p, t.c[0].tpage);
    for (k = 0; k < 4; k++) {
        rgb[k] = cols.c[0][k];
    }
    if (news != 0 && (news[3] >= 0 || news[6] != 0 || news[7] != 0 || news[8] != 0)) {
        for (k = 0; k < 3; k++) {
            rgb[k] += (0xC8 - rgb[k]) * phase / 32;
        }
    }
    p = Draw_Panel(ot, p, x + 0x18, y, (s16)t.c[0].w, t.c[0].h, 3, rgb, 0x80, 0);
    y += 0x16;
    for (i = 0; i < 3; i++) {
        u8 *e = rec + 0xC + i * 12;

        hot = news != 0 && i == news[3];
        p = Records_DrawRow(ot, p, x + 0x18, y, i, e, hot);
        p = Records_DrawTime(ot, p, x + 0x34, y, *(s32 *)e, hot);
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
    p = Draw_Panel(ot, p, x + 0x18, y, (s16)t.c[1].w, t.c[1].h, 3, cols.c[1], 0x80, 0);
    y += left < 0x16 ? left : 0x16;
    for (i = 0; i < 3; i++) {
        g_SectionLabel[1] = '1' + i;
        p = Records_DrawText(ot, p, x + 0x18 + i * 0x5E, y, g_SectionLabel);
        p = Records_DrawTime(ot, p, x + 0x2C + i * 0x5E, y, ((s32 *)rec)[i], news != 0 && news[6 + i] != 0);
    }
    p = Draw_Panel(ot, p, x + 0x18, y, 0x110, 0x10, 3, cols.c[1], 0x80, 0);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, CourseRecords_DrawTimes);
#endif
