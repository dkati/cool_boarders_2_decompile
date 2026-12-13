extern u32 *MatchPanel_SlideIn();

#ifdef NON_MATCHING
void Hud_DrawMatchPanel(ShWidget *w, s32 *frame, s32 hold, s32 *rule) {
    g_NextPrim = MatchPanel_SlideIn(w->unk4, g_NextPrim, rule, frame, hold, g_Race->mode != 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawMatchPanel);
#endif
