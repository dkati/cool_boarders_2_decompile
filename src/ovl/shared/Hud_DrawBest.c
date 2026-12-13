typedef struct {
    u8 b[4];
} S80078470;
extern S80078470 sd_comb_80099210;
extern void Text_DrawTime();
extern s32 Text_DrawNumber();
extern void Text_Draw();

#ifdef NON_MATCHING
void Hud_DrawBest(ShWidget *w, s32 x, s32 y, s32 a3, s32 a4, s32 a5) {
    u8 *ot = w->unk4 + 0xC;
    S80078470 c = sd_comb_80099210;

    Text_DrawTime(w, x, y, a3);
    y += 9;
    Text_DrawTime(w, x, y, a4);
    y += 9;
    Text_DrawNumber(ot, a5, x, y, 5, -1);
    Text_Draw(w->unk4 + 0xC, g_TextFont, &c, x + 0x28, y, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawBest);
#endif
