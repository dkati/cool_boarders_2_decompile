typedef struct {
    EndMenuCell c[3];
} EndMenuCells;
extern EndMenuCells g_EndMenuItems;
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Records_DrawArrows();

#ifdef NON_MATCHING
/* A 3-item menu of picture labels at x + 240, stacked from y + 48; the
   selected one gets the pulsing cursor */
void *EndMenu_DrawItems(u_long *ot, void *p, s32 a2, s32 y, s32 x, s32 dy, s32 sel, s32 t) {
    EndMenuCells tab = g_EndMenuItems;
    EndMenuCell *c;
    s32 off = 0x30;

    x += 0xF0;
    for (c = tab.c; c < &tab.c[3]; c++) {
        p = Draw_Sprite(ot, p, x, y + off + dy, c, 0x80);
        p = Draw_TexturePage(ot, p, c->tpage);
        if (c == &tab.c[sel]) {
            p = Records_DrawArrows(ot, p, c->w / 2 + x, off + c->h / 2 + (dy - 8), c->w - ((t % 16) / 2 - 0x16));
        }
        off = off + 0x10 + c->h;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, EndMenu_DrawItems);
#endif
