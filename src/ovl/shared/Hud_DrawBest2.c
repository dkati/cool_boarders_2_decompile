extern void Text_DrawTime();

#ifdef NON_MATCHING
void Hud_DrawBest2(DrawTable *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    Text_DrawTime(a0, a1, a2, a3);
    Text_DrawTime(a0, a1, a2 + 9, a4);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawBest2);
#endif
