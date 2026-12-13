extern SPRT *g_HudSprites;    /* the picture set: sprites */
extern DR_MODE *g_HudModes; /* and their draw modes */
extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Draw picture 2 with its middle at x */
void Hud_DrawRiderMark(ShWidget *w, s32 x) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = g_HudSprites + 2;

    s->x0 = x - (s16)s->w / 2;
    Draw_AddSprite(ot, s);
    Draw_AddMode(ot, g_HudModes + 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawRiderMark);
#endif
