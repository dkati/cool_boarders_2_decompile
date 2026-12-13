extern SPRT *g_HudSprites;    /* the picture set: sprites */
extern DR_MODE *g_HudModes; /* and their draw modes */
extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Draw picture 16 at its own place */
void Hud_DrawReplayPicture(ShWidget *w) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);

    Draw_AddSprite(ot, g_HudSprites + 16);
    Draw_AddMode(ot, g_HudModes + 16);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawReplayPicture);
#endif
