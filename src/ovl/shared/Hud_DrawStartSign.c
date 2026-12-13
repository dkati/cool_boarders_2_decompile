extern u32 *StartSign_Draw(u8 *, u32 *, s32 *, s32);

void Hud_DrawStartSign(DrawTable *a, s32 *frame, s32 hold) {
    g_NextPrim = StartSign_Draw((u8 *)(a->org + 3), g_NextPrim, frame, hold);
}
