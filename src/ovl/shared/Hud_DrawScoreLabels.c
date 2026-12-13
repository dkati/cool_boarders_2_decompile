/* for: comb free omt sbc1 tm */
#define PIC(i) \
    Draw_AddSprite(ot, &g_HudSprites[i]); \
    Draw_AddMode(ot, &g_HudModes[i])
#define PIC_AT(i, x, y) \
    g_HudSprites[i].x0 = (x); \
    g_HudSprites[i].y0 = (y); \
    PIC(i)
extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Pictures of the score panel: kind 0 all in their own places (COMB draws
   these for every kind), the others one picture at x, y (kind 5: three
   below each other) */
void Hud_DrawScoreLabels(DrawTable *w, s32 x, s32 y, u32 kind) {
    u8 *ot = (u8 *)(w->org + 3);

#ifndef OVL_COMB
    if (kind == 0)
#endif
    {
        PIC(9);
        PIC(5);
        PIC(6);
        PIC(7);
    }
    switch (kind) {
    case 0:
        PIC(10);
        break;
    case 5:
        PIC_AT(9, x, y);
        PIC_AT(14, x, y + 0x10);
        PIC_AT(15, x, y + 0x20);
        break;
    case 3:
        PIC_AT(10, x, y);
        break;
    case 4:
        PIC_AT(12, x, y);
        break;
    case 2:
        PIC_AT(11, x, y);
        break;
    default:
        PIC_AT(9, x, y);
        break;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawScoreLabels);
#endif
#undef PIC
#undef PIC_AT
