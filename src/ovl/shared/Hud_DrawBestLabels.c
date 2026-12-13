/* for: comb free hp omt sbc1 tm vs */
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
/* Pictures of the trick score: the frame, then the one for kind (0 and 1,
   2, others) at a fixed place */
void Hud_DrawBestLabels(DrawTable *w, s32 kind) {
    u8 *ot = (u8 *)(w->org + 3);
    s32 i = kind == 2 ? 6 : kind == 0 || kind == 1 ? 5 : 7;
    SPRT *s;
    s32 x, y;

    PIC(3);
    PIC(4);
    s = &g_HudSprites[i];
    x = s->x0;
    y = s->y0;
    PIC_AT(i, 0x34, -0x4A);
    s->x0 = x;
    s->y0 = y;
    PIC(8);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawBestLabels);
#endif
#undef PIC
#undef PIC_AT
