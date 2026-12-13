/* for: main_sel mode_sel */
typedef struct { s16 px, py, cx, cy, u, v, x, y, w, h; } MenuItemPicture;
#ifdef OVL_MODE_SEL
#define PIC_LAST g_MenuPicture
#else
#define PIC_LAST g_BoardPicture
#endif
extern POLY_FT4 *PIC_LAST;

#ifdef NON_MATCHING
#ifdef OVL_MODE_SEL
/* The four items of a menu below each other; item sel is bright */
#else
/* A picture in two parts side by side: bright for sel 3 and 10, else half
   transparent (darkest for 11) */
#endif
void *Menu_DrawItems(DrawTable *ot, void *p, s16 sel) {
#ifdef OVL_MODE_SEL
    static const MenuItemPicture t[4] = {
        { 0x200, 0, 0x330, 0x1CB, 0xB0, 0x80, -0x28, -0x3C, 0x50, 0x10 },
        { 0x200, 0, 0x340, 0x1CF, 0, 0x80, -0x28, -0x1E, 0x50, 0x10 },
        { 0x200, 0, 0x340, 0x1CF, 0x80, 0x60, -0x28, 0, 0x50, 0x10 },
        { 0x200, 0, 0x330, 0x1CB, 0x80, 0x30, -0x28, 0x1E, 0x60, 0x10 },
    };
#else
    static const MenuItemPicture t[2] = {
        { 0x200, 0x100, 0x350, 0x1C7, 0xD0, 0x40, 0x1F, -0x44, 0x30, 0x80 },
        { 0x240, 0x100, 0x350, 0x1C7, 0, 0, 0x4F, -0x44, 0x50, 0x80 },
    };
#endif
    const MenuItemPicture *c = t;
    s32 buf = GsGetActiveBuff();
    POLY_FT4 *q = p;
    s32 i;

    for (i = 0; i < (s32)(sizeof(t) / sizeof(t[0])); i++, c++, q++) {
        PIC_LAST = q;
        setlen(q, 9);
        setcode(q, 0x2C);
        q->tpage = GetTPage(0, 0, c->px, c->py);
        q->clut = GetClut(c->cx, c->cy);
#ifdef OVL_MODE_SEL
        MENU_PIC(q, c->u, c->v, c->u + c->w - 1, c->v + c->h - 1, c->x, c->y, c->x + c->w - 1, c->y + c->h - 1);
        q->r0 = q->g0 = q->b0 = i == sel ? 0x7F : 0x26;
        addPrim(&ot[buf].org[1], q);
#else
        MENU_PIC(q, c->u, c->v, c->u + c->w - 1, c->v + c->h - 1, c->x, c->y, c->x + c->w, c->y + c->h);
        if (sel == 3 || sel == 10) {
            q->r0 = q->g0 = q->b0 = 0x7F;
        } else {
            q->code |= 2;
            q->r0 = q->g0 = q->b0 = sel == 11 ? 0x32 : 0x4C;
        }
        addPrim(&ot[buf].org[0x1FFE], q);
#endif
    }
    return q;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Menu_DrawItems);
#endif
#undef PIC_LAST
