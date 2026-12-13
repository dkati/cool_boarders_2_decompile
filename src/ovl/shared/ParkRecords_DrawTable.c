/* for: mode_sel tm */
typedef struct { u8 c[2][4]; } S800883D0_C;
extern S800883D0_C g_ParkTableColumns;
extern TexCell g_ParkTableTitle;
extern u8 g_ParkRecords[];        /* 3 entries of 0x10 bytes */
extern void *ParkRecords_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *Draw_Panel();
extern void *Draw_Sprite();
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* The trick ranking at (x, y): three rows; row sel stands out, glow (0 to
   255) brightens its frame */
void *ParkRecords_DrawTable(u_long *ot, void *p, s32 x, s32 y, s32 sel, s32 glow) {
    S800883D0_C cols = g_ParkTableColumns;
    TexCell title = g_ParkTableTitle;
    u8 rgb[4];
    s32 i, k;

    x += 0x14;
    y += 0x3C;
    p = Draw_Sprite(ot, p, x, y, &title, 0x90);
    p = Draw_TexturePage(ot, p, title.tpage);
    p = Draw_Panel(ot, p, x, y, (s16)title.w, title.h, 3, cols.c[0], 0x80, 0);
    y += 0x16;
    for (i = 0; i < 3; i++) {
        p = ParkRecords_DrawRow(ot, p, x, y, i, g_ParkRecords + i * 0x10, i == sel);
        for (k = 0; k < 4; k++) {
            rgb[k] = cols.c[0][k];
        }
        if (i == sel) {
            for (k = 0; k < 3; k++) {
                rgb[k] += (0xFF - rgb[k]) * glow / 255;
            }
        }
        p = Draw_Panel(ot, p, x, y, 0x118, 0x16, 3, rgb, 0x80, 0);
        y += 0x1C;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ParkRecords_DrawTable);
#endif
