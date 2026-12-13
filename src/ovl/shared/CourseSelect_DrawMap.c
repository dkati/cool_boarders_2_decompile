/* for: main_sel */
extern POLY_FT4 *g_MenuPicture;

#ifdef NON_MATCHING
/* The course's map at (x, y): bright in states 2 and 10, darkest in 11 */
void *CourseSelect_DrawMap(DrawTable *ot, void *p, s32 x, s32 y, s16 sel) {
    POLY_FT4 *q = p;

    g_MenuPicture = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(1, 0, 0x240, 0x100);
    q->clut = GetClut(0x300, 0x1C6);
    MENU_PIC(q, 0, 0x80, 0x70, 0xD0, x - 0xA0, y - 0x78, x - 0x30, y - 0x28);
    q->r0 = q->g0 = q->b0 = sel == 2 || sel == 10 ? 0x7F : sel == 11 ? 0x32 : 0x4C;
    addPrim(&ot[GsGetActiveBuff()].org[0x1FFC], q);
    return q + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, CourseSelect_DrawMap);
#endif
