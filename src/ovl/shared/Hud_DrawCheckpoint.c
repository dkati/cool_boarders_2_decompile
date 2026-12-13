/* for: comb free hp sbc2 tm vs */
extern u32 *Checkpoint_Draw();
#ifdef OVL_VS
extern u32 *Checkpoint_DrawSmallGap();
#endif

#if defined(NON_MATCHING) || !defined(OVL_VS)
/* The panel of a checkpoint. flags: 1 = the word, 2 = the time between the riders; below 0 (two
   players) = only the time, with -1 and -2 for how the screen is split */
void Hud_DrawCheckpoint(DrawTable *w, s32 flags, s32 *frame, s32 hold, s32 gap) {
#ifdef OVL_VS
    if (flags < 0) {
        g_NextPrim = Checkpoint_DrawSmallGap(w->org + 3, g_NextPrim, ~flags, frame, hold, gap);
    } else
#endif
    g_NextPrim = Checkpoint_Draw(w->org + 3, g_NextPrim, flags, frame, hold, gap);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawCheckpoint);
#endif
