extern u32 *Checkpoint_Draw();

void Hud_DrawCheckpoint(ShWidget *w, s32 a1, s32 a2, s32 a3, s32 a4) {
    g_NextPrim = Checkpoint_Draw(w->unk4 + 0xC, g_NextPrim, a1, a2, a3, a4);
}
