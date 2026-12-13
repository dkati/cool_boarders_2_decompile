extern void *Heap_Alloc(u32 size);
extern SPRT *g_HudSprites;
extern DR_MODE *g_HudModes;

#ifdef NON_MATCHING
/* Room for the picture set */
s32 Hud_AllocPictures(void) {
    g_HudSprites = Heap_Alloc(0x168);
    if (g_HudSprites == NULL) {
        return 0;
    }
    g_HudModes = Heap_Alloc(0xD8);
    return g_HudModes != NULL ? -1 : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_AllocPictures);
#endif
