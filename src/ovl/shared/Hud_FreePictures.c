/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern s32 Heap_Free(void *ptr);

#ifdef NON_MATCHING
void Hud_FreePictures(void) {
    Heap_Free(g_HudSprites);
    Heap_Free(g_HudModes);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_FreePictures);
#endif
