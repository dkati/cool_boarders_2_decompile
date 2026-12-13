extern u32 *MatchPanel_SlideIn();

#ifdef NON_MATCHING
void Hud_DrawMatchPanel(DrawTable *w, s32 *frame, s32 hold, s32 *rule) {
    g_NextPrim = MatchPanel_SlideIn(w->org, g_NextPrim, rule, frame, hold, g_Race->mode != 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawMatchPanel);
#endif
