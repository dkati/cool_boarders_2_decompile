/* for: mode_sel */
extern POLY_FT4 *g_MenuPicture;
extern u16 g_AutoSave;
extern char g_AutoSaveOnText[], g_AutoSaveOffText[];
extern void *Options_DrawBigText(DrawTable *ot, void *p, char *text, s16 x, s16 y, u16 on);

#ifdef NON_MATCHING
/* The choice of one or two (g_AutoSave): its title, at the top in state 6, and
   the two figures; the chosen one is bright in states 4 and 6 */
void *Options_DrawAutoSave(DrawTable *ot, void *p, s16 sel) {
    POLY_FT4 *q = p;
    s32 on = sel == 4 || sel == 6;

    g_MenuPicture = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x2C0, 0x100);
    q->clut = GetClut(0x3E0, 0x1C9);
    q->r0 = q->g0 = q->b0 = on ? 0x7F : 0x26;
    if (sel == 6) {
        MENU_PIC(q, 0, 0x48, 0x68, 0x60, -0x90, -0x68, -0x28, -0x50);
    } else {
#ifdef PORT
        MENU_PIC(q, 0, 0x48, 0x68, 0x60, -0x80, 0x28 - OPTIONS_UP, -0x18, 0x40 - OPTIONS_UP);
#else
        MENU_PIC(q, 0, 0x48, 0x68, 0x60, -0x80, 0x28, -0x18, 0x40);
#endif
    }
    addPrim(&ot[GsGetActiveBuff()].org[1], q);
#ifdef PORT
    p = Options_DrawBigText(ot, q + 1, g_AutoSaveOnText, 0x30, 0xBC - OPTIONS_UP, on && g_AutoSave != 0);
    return Options_DrawBigText(ot, p, g_AutoSaveOffText, 0x60, 0xBC - OPTIONS_UP, on && g_AutoSave == 0);
#else
    p = Options_DrawBigText(ot, q + 1, g_AutoSaveOnText, 0x30, 0xBC, on && g_AutoSave != 0);
    return Options_DrawBigText(ot, p, g_AutoSaveOffText, 0x60, 0xBC, on && g_AutoSave == 0);
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Options_DrawAutoSave);
#endif
