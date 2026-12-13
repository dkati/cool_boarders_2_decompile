/* for: main_sel */
extern POLY_FT4 *g_MenuPicture;

#ifdef NON_MATCHING
/* The panel behind the course's picture: solid and bright in states 2 and 10,
   else half transparent, darkest in 11 */
void *CourseSelect_DrawPanel(DrawTable *ot, void *p, s32 x, s32 y, s16 sel) {
    POLY_FT4 *q = p;

    g_MenuPicture = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x200, 0x100);
    q->clut = GetClut(0x340, 0x1C7);
    MENU_PIC(q, 0, 0xA0, 0xCF, 0xFF, x - 0xA0, y - 0x78, x + 0x30, y - 0x18);
    if (sel == 2 || sel == 10) {
        q->r0 = q->g0 = q->b0 = 0x7F;
    } else {
        q->code |= 2;
        q->r0 = q->g0 = q->b0 = sel == 11 ? 0x32 : 0x4C;
    }
    addPrim(&ot[GsGetActiveBuff()].org[0x1FFE], q);
    return q + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, CourseSelect_DrawPanel);
#endif
