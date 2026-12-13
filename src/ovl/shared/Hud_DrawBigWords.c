extern s32 g_BigWordPlace;
extern u32 *BigWords_Draw();

void Hud_DrawBigWords(DrawTable *w, s32 what, s32 *frame, s32 hold, s32 place) {
    g_BigWordPlace = place - 1;
    g_NextPrim = BigWords_Draw(w->org + 3, g_NextPrim, what, frame, hold);
}
