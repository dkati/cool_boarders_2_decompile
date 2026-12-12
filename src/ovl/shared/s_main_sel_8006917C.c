/* for: main_sel mode_sel */
extern POLY_FT4 *sd_main_sel_8007C184;

#ifdef NON_MATCHING
#ifdef OVL_MODE_SEL
/* The title picture at the top left */
void *s_main_sel_8006917C(ShGsOT *ot, void *p) {
    POLY_FT4 *q = p;

    sd_main_sel_8007C184 = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x240, 0x100);
    q->clut = GetClut(0x380, 0x1C9);
    q->r0 = q->g0 = q->b0 = 0x7F;
    MENU_PIC(q, 0, 0xA0, 0x58, 0xB8, -0x90, -0x68, -0x38, -0x50);
    addPrim(&ot[GsGetActiveBuff()].org[1], q);
    return q + 1;
}
#else
/* A 16 x 16 mark in a list, y from the top of the screen */
void *s_main_sel_8006917C(ShGsOT *ot, void *p, s32 y) {
    POLY_FT4 *q = p;

    sd_main_sel_8007C184 = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x140, 0);
    q->clut = GetClut(0x320, 0x1D0);
    q->r0 = q->g0 = q->b0 = 0x7F;
    MENU_PIC(q, 0x50, 0xE0, 0x60, 0xF0, 0x28, y - 0x78, 0x38, y - 0x68);
    addPrim(&ot[GsGetActiveBuff()].org[8187], q);
    return q + 1;
}
#endif
#else
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_8006917C);
#endif
