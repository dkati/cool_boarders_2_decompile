/* for: mode_sel */
extern POLY_FT4 *sd_main_sel_8007C184;
extern u16 D_80047D10;
extern char D_8006FCC0[], D_8006FCC4[];
extern void *func_80065978(ShGsOT *ot, void *p, char *text, s16 x, s16 y, u16 on);

#ifdef NON_MATCHING
/* The choice of one or two (D_80047D10): its title, at the top in state 6, and
   the two figures; the chosen one is bright in states 4 and 6 */
void *func_80064B04(ShGsOT *ot, void *p, s16 sel) {
    POLY_FT4 *q = p;
    s32 on = sel == 4 || sel == 6;

    sd_main_sel_8007C184 = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x2C0, 0x100);
    q->clut = GetClut(0x3E0, 0x1C9);
    q->r0 = q->g0 = q->b0 = on ? 0x7F : 0x26;
    if (sel == 6) {
        MENU_PIC(q, 0, 0x48, 0x68, 0x60, -0x90, -0x68, -0x28, -0x50);
    } else {
        MENU_PIC(q, 0, 0x48, 0x68, 0x60, -0x80, 0x28, -0x18, 0x40);
    }
    addPrim(&ot[GsGetActiveBuff()].org[1], q);
    p = func_80065978(ot, q + 1, D_8006FCC0, 0x30, 0xBC, on && D_80047D10 != 0);
    return func_80065978(ot, p, D_8006FCC4, 0x60, 0xBC, on && D_80047D10 == 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064B04);
#endif
