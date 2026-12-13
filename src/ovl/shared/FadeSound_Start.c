#ifdef NON_MATCHING
/* An effect on voice 20 that fades in and out */
extern s32 g_FadeInTime; /* pictures to fade in, -1 = not now */
extern s32 g_FadeOutTime; /* pictures to fade out, -1 = not now */
extern s16 g_FadeSoundVolume; /* its full volume */
extern s32 g_FadeTime; /* pictures since the fade began */
extern void Sound_PlayEffectOn();

void FadeSound_Start(s32 id, s32 fade, s32 vol) {
    g_FadeInTime = fade;
    g_FadeSoundVolume = vol;
    g_FadeOutTime = -1;
    g_FadeTime = 0;
    Sound_PlayEffectOn(0x5CE, 0x100000, id, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, FadeSound_Start);
#endif
