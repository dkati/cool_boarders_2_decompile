/* for: main_sel mode_sel */
#ifdef OVL_MODE_SEL
extern POLY_FT4 *g_MenuPicture;
#else
extern POLY_FT4 *g_BackgroundPicture;
#endif

#ifdef NON_MATCHING
#ifdef OVL_MODE_SEL
/* One picture of the mode menu, bright while item 3 is chosen */
void *Menu_DrawTopPicture(DrawTable *ot, void *p, s16 sel) {
    POLY_FT4 *q = p;

    g_MenuPicture = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x280, 0);
    q->clut = GetClut(0x370, 0x1C9);
    q->r0 = q->g0 = q->b0 = sel == 3 ? 0x7F : 0x26;
#ifdef PORT /* where the board editor was */
    MENU_PIC(q, 0x58, 0xA0, 0xB8, 0xB8, 0x10, -0x3C, 0x70, -0x24);
#else
    MENU_PIC(q, 0x58, 0xA0, 0xB8, 0xB8, 0x10, -0xA, 0x70, 0xE);
#endif
    addPrim(&ot[GsGetActiveBuff()].org[1], q);
    return q + 1;
}
#else
/* The picture at the top right of the menu, brighter when on */
void *Menu_DrawTopPicture(DrawTable *ot, void *p, s16 on) {
    POLY_FT4 *q = p;

    g_BackgroundPicture = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(1, 0, 0x200, 0x100);
    q->clut = GetClut(0x300, 0x1C5);
    q->r0 = q->g0 = q->b0 = on ? 0x4C : 0x32;
    MENU_PIC(q, 0, 0, 0x80, 0x40, 0x20, -0x78, 0xA0, -0x38);
    addPrim(&ot[GsGetActiveBuff()].org[8191], q);
    return q + 1;
}
#endif
#else
INCLUDE_ASM(OVL_ASM_DIR, Menu_DrawTopPicture);
#endif
