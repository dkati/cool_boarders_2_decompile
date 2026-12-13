extern u32 *MatchPanel_SlideIn();

#ifdef NON_MATCHING
void Hud_DrawMatchPanel(ShWidget *w, s32 a1, s32 a2, s32 a3) {
    g_NextPrim = MatchPanel_SlideIn(w->unk4, g_NextPrim, a3, a1, a2, g_Race->mode != 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawMatchPanel);
#endif
