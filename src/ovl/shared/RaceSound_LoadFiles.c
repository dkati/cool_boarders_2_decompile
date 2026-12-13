#ifdef NON_MATCHING
extern void Sound_PrepareLoad();
extern void Sound_StartLoad();
extern s16 Sound_IsLoading();

/* Load effects and voices, and wait until they are there */
void RaceSound_LoadFiles(s32 effects, s32 voices) {
    Sound_PrepareLoad();
    VSync(3);
    Sound_StartLoad(effects, voices, -1);
    while (Sound_IsLoading() != 0) {
        VSync(0);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceSound_LoadFiles);
#endif
