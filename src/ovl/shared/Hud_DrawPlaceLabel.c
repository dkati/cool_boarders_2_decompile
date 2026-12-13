extern SPRT *g_HudSprites;    /* the picture set: sprites */
extern DR_MODE *g_HudModes; /* and their draw modes */
extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Draw picture 1 moved by (x, y) from its own place */
void Hud_DrawPlaceLabel(ShWidget *w, s32 x, s32 y) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = g_HudSprites + 1;
    s16 x0 = s->x0, y0 = s->y0;

    s->x0 = x0 + x;
    s->y0 = y0 + y;
    Draw_AddSprite(ot, s);
    Draw_AddMode(ot, g_HudModes + 1);
    s->x0 = x0;
    s->y0 = y0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawPlaceLabel);
#endif
