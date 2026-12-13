#ifdef NON_MATCHING
extern s32 g_SurfaceNoiseSpeed[5]; /* how much speed brightens the noise, by surface */
extern s32 g_SurfaceNoiseClock[5]; /* its brightness when slow */
extern s32 g_SurfaceNoiseVolume[5]; /* loudness of the noise */
extern s32 g_SurfaceVolume[5]; /* loudness of the surface */
extern u16 g_SoundPaused;          /* paused */
extern s16 g_EffectVolume;          /* volume of effects */
extern s32 rsin();

/* Once a picture: the sound follows the speed, how far the board is across (angle), whether it is on
   the ground, and the surface; `more`: 7/4 as loud */
s32 BoardSound_Update(s32 speed, s32 angle, s32 ground, s32 kind, s32 more) {
    SpuVoiceAttr attr;
    s32 across = (s16)angle;
    s32 effects = (u8)g_EffectVolume;
    s32 loud = 0;
    s32 v;

    if (speed > 224) {
        speed = 224;
    }
    if (across < 0) {
        across = -across;
    }
    if (ground) {
        loud = ((rsin((s16)across) >> 5) + 32) * speed;
        if (kind == 1) {
            if ((s16)across >= 1024) {
                across = 2048 - across;
            }
            v = (s16)across;
            if (v < 768) {
                v = v * 3 / 4;
            } else if (v < 819) {
                v = (v - 819) * 5 / 3 + 614;
            } else {
                v = v * 2 - 1024;
            }
            loud = (v * speed >> 5) + speed * 2;
        } else {
            loud = speed * 6 + (loud >> 4);
        }
        if (more) {
            loud = loud * 7 / 4;
        }
        g_BoardVolume = (g_BoardVolume + loud) / 2;
    } else {
        g_BoardVolume -= g_BoardVolume / 4;
        if (g_BoardVolume < 0) {
            g_BoardVolume = 0;
        }
    }

    attr.voice = 0x200000;
    attr.pitch = g_SurfacePitch[kind];
    v = g_SoundPaused == 0 ? effects * (g_BoardVolume * g_SurfaceVolume[kind]) >> 12 : 0;
    attr.volume.left = attr.volume.right = v < 0x4000 ? v : 0x3FFF;
    if (kind == g_BoardSurface) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH;
        SpuSetVoiceAttr(&attr);
    } else {
        SpuSetKey(0, 0x200000);
        if (kind != 2) {
            attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
            attr.addr = g_EffectAddr + g_EffectOffsets[g_SurfaceEffect[kind]];
            SpuSetKeyOnWithAttr(&attr);
        }
        g_BoardSurface = kind;
    }

    if (ground) {
        v = speed * 4 + (((rsin((s16)across) >> 5) + 16) * speed >> 4);
        if (more) {
            v = v * 7 / 4;
        }
        g_NoiseVolume = (g_NoiseVolume * 3 + v) / 4;
    } else {
        g_NoiseVolume -= g_NoiseVolume / 4;
    }
    g_NoiseClock = (g_NoiseClock + g_SurfaceNoiseClock[kind] + speed * g_SurfaceNoiseSpeed[kind] / 224) / 2;
    attr.voice = 0x400000;
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    v = g_SoundPaused == 0 ? effects * (g_NoiseVolume * g_SurfaceNoiseVolume[kind]) >> 13 : 0;
    attr.volume.left = attr.volume.right = v < 0x4000 ? v : 0x3FFF;
    SpuSetVoiceAttr(&attr);
    SpuSetNoiseClock(g_NoiseClock);
    return loud;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardSound_Update);
#endif
