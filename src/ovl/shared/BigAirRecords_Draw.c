/* for: main_sel omt */
#ifdef OVL_OMT
#define NAME_CLUT 0x733E
extern void Sound_PlayEffect();
#else
#define NAME_CLUT 0x73FA
#endif
extern TexCell g_BigAirTableTitle;
extern S800896C0_F g_SmallFont2;
extern S800896C0_C g_SmallFont2Colour;
extern char *g_BigAirNames[3];     /* course names */
extern void *BigAirRecords_DrawTable(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 sel, s32 glow);
extern void *Draw_Text();
extern void *Draw_Sprite();
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* One page of the course rankings: title, course name, table. st = {course,
   last course, result, place to show, two counters}; any button of 0x870 ends
   the screen (result -1). */
void *BigAirRecords_Draw(u_long *ot, void *p, s32 keys, s32 *st, s32 x, s32 y) {
    TexCell title = g_BigAirTableTitle;
    S800896C0_F font = g_SmallFont2;
    S800896C0_C rgb = g_SmallFont2Colour;
    s32 result = st[2];

    if (keys != -1 && (keys & 0x870)) {
#ifdef OVL_OMT
        Sound_PlayEffect(0x12, 0x80);
#endif
        result = -1;
    }
    p = Draw_Sprite(ot, p, x + 0x10, y + 0x10, &title, 0x80);
    p = Draw_TexturePage(ot, p, title.tpage);
    rgb.b[0] = rgb.b[1] = rgb.b[2] = 0x80;
    p = Draw_Text(ot, p, &font, NAME_CLUT, x + 0x80, y + 0x18, g_BigAirNames[st[0]], &rgb, 0x81);
    p = BigAirRecords_DrawTable(ot, p, st[0], x, y, st[3], 0);
    if (st[4] > 0) {
        st[4]--;
    }
    if (st[5] > 0) {
        st[5]--;
    }
    st[2] = result;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigAirRecords_Draw);
#endif
#undef NAME_CLUT
