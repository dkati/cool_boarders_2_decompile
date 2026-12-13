extern u32 *Checkpoint_Draw();

void Hud_DrawCheckpoint(DrawTable *w, s32 flags, s32 *frame, s32 hold, s32 gap) {
    g_NextPrim = Checkpoint_Draw(w->org + 3, g_NextPrim, flags, frame, hold, gap);
}
