/* for: main_sel mode_sel omt */
typedef struct { u8 c[2][4]; } S800862C4_C;
typedef struct { TexCell c[2]; } S800862C4_T;
#ifdef OVL_OMT
#define RANK_ROW Records_DrawRow
#define RANK_PTS Records_DrawPoints
#else
#define RANK_ROW BigAirRecords_DrawRow
#define RANK_PTS BigAirRecords_DrawPoints
#endif
extern S800862C4_C g_BigAirTableColumns;
extern S800862C4_T g_BigAirTableHeadings;
extern u8 g_BigAirRecords[];        /* 0x68 bytes per course: three entries, two name lines */
extern void *RANK_ROW(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *RANK_PTS(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);
extern void *BigAirRecords_DrawText(u_long *ot, void *pk, s32 x, s32 y, char *text);
extern void *Draw_Panel();
extern void *Draw_Sprite();
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* The ranking of one course at (x, y): the best run with the two lines of its
   trick's name, then the second and third. Row sel stands out, glow (0 to 255)
   brightens its frame. */
void *BigAirRecords_DrawTable(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 sel, s32 glow) {
    S800862C4_C cols = g_BigAirTableColumns;
    S800862C4_T t = g_BigAirTableHeadings;
    u8 *e = g_BigAirRecords + course * 0x68;
    u8 rgb[4];
    s32 i, j, k, yy;

    yy = y + 0x3C;
    p = Draw_Sprite(ot, p, x + 0x18, yy, &t.c[0], 0x80);
    p = Draw_TexturePage(ot, p, t.c[0].tpage);
    p = Draw_Sprite(ot, p, (s16)t.c[0].w + x + 0x18, yy, &t.c[1], 0x80);
    p = Draw_TexturePage(ot, p, t.c[1].tpage);
    p = Draw_Panel(ot, p, x + 0x18, yy, (s16)t.c[0].w + (s16)t.c[1].w, t.c[0].h, 3, cols.c[0], 0x80, 0);
    yy = y + 0x52;
    for (i = 0; i < 3; i++) {
        p = RANK_ROW(ot, p, x + 0x18, yy, i, e + i * 12, sel == 0);
        p = RANK_PTS(ot, p, x + 0x3C, yy, *(s32 *)(e + i * 12), sel == i, 0);
        for (k = 0; k < 4; k++) {
            rgb[k] = cols.c[0][k];
        }
        if (sel == i) {
            for (k = 0; k < 3; k++) {
                rgb[k] += (0xFF - rgb[k]) * glow / 255;
            }
        }
        p = Draw_Panel(ot, p, x + 0x18, yy, 0x110, 0x10, 3, rgb, 0x80, 0);
        yy += 0x16;
        if (i == 0) {
            for (j = 0; j < 2; j++) {
                p = BigAirRecords_DrawText(ot, p, x + 0x18, yy, (char *)e + 0x24 + j * 0x22);
                p = Draw_Panel(ot, p, x + 0x18, yy, 0x110, 0x10, 3, cols.c[1], 0x80, 0);
                yy += 0x16;
            }
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigAirRecords_DrawTable);
#endif
#undef RANK_ROW
#undef RANK_PTS
