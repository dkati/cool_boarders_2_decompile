extern SPRT *g_HudSprites;    /* the picture set: sprites */
extern DR_MODE *g_HudModes; /* and their draw modes */
extern void Draw_AddSprite();
extern void Draw_AddMode();

/* Draw the last picture of the set (17) */
void Hud_DrawDemoPicture(ShWidget *w) {
    u8 *ot = (u8 *)w->unk4 + 0xC;

    Draw_AddSprite(ot, &g_HudSprites[17]);
    Draw_AddMode(ot, &g_HudModes[17]);
}
