extern s32 g_BigWordPlace;
extern u32 *BigWords_Draw();

void Hud_DrawBigWords(ShWidget *w, s32 a1, s32 a2, s32 a3, s32 a4) {
    g_BigWordPlace = a4 - 1;
    g_NextPrim = BigWords_Draw(w->unk4 + 0xC, g_NextPrim, a1, a2, a3);
}
