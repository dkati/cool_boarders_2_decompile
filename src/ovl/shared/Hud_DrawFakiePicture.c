extern SPRT *g_HudSprites;    /* the picture set: sprites */
extern DR_MODE *g_HudModes; /* and their draw modes */
extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Draw picture 13 at (x, y) */
void Hud_DrawFakiePicture(DrawTable *w, s32 x, s32 y) {
    u32 *ot = w->org + 3;
    SPRT *s = g_HudSprites + 13;

    s->x0 = x;
    s->y0 = y;
    Draw_AddSprite(ot, s);
    Draw_AddMode(ot, g_HudModes + 13);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawFakiePicture);
#endif
