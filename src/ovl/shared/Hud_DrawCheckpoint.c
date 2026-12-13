extern u32 *Checkpoint_Draw();

void Hud_DrawCheckpoint(ShWidget *w, s32 flags, s32 *frame, s32 hold, s32 gap) {
    g_NextPrim = Checkpoint_Draw(w->unk4 + 0xC, g_NextPrim, flags, frame, hold, gap);
}
