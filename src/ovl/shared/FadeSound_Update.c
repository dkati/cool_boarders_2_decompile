#ifdef NON_MATCHING
extern void Sound_SetVoiceVolume();

/* Once a picture; fade > 0 = fade out in so many pictures. Returns the volume */
s32 FadeSound_Update(s32 fade, s32 slow) {
    s32 vol;

    if (fade > 0) {
        g_FadeOutTime = fade;
        g_FadeInTime = -1;
        g_FadeTime = 0;
    }
    if ((g_FadeInTime > 0 && g_FadeTime < g_FadeInTime) ||
        (g_FadeOutTime > 0 && g_FadeTime < g_FadeOutTime)) {
        g_FadeTime++;
    } else {
        g_FadeTime = 0;
    }
    vol = g_FadeSoundVolume;
    if (g_FadeInTime > 0) {
        if (g_FadeTime < g_FadeInTime) {
            if (slow == 0) {
                g_FadeTime++;
            }
            vol = vol * g_FadeTime / g_FadeInTime;
        } else {
            g_FadeInTime = -1;
        }
    } else if (fade > 0) {
        if (g_FadeTime < g_FadeOutTime) {
            if (slow == 0) {
                g_FadeTime++;
            }
            vol = vol * (g_FadeOutTime - g_FadeTime) / g_FadeOutTime;
        } else {
            g_FadeOutTime = -1;
            vol = 0;
        }
    }
    Sound_SetVoiceVolume(0x100000, vol);
    return vol;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, FadeSound_Update);
#endif
