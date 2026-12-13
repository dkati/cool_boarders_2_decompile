extern SPRT *g_HudSprites;    /* the picture set: sprites */
extern DR_MODE *g_HudModes; /* and their draw modes */
extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Draw picture 0 at (x, y); ot = the list itself, not a widget */
void Hud_DrawSpeedUnit(u32 *ot, s32 x, s32 y) {
    SPRT *s = g_HudSprites;

    s->x0 = x;
    s->y0 = y;
    Draw_AddSprite(ot, s);
    Draw_AddMode(ot, g_HudModes);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawSpeedUnit);
#endif
