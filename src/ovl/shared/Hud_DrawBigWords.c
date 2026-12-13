extern s32 g_BigWordPlace;
extern u32 *BigWords_Draw();

void Hud_DrawBigWords(ShWidget *w, s32 what, s32 *frame, s32 hold, s32 place) {
    g_BigWordPlace = place - 1;
    g_NextPrim = BigWords_Draw(w->unk4 + 0xC, g_NextPrim, what, frame, hold);
}
