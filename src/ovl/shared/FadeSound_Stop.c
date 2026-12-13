#ifdef NON_MATCHING
/* Stop it */
void FadeSound_Stop(void) {
    g_FadeInTime = -1;
    g_FadeOutTime = -1;
    g_FadeSoundVolume = 0;
    g_FadeTime = 0;
    SpuSetKey(0, 0x100000);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, FadeSound_Stop);
#endif
