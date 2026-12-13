#ifdef NON_MATCHING
/* The board on the ground: voice 21 plays the sound of the surface (kind; 2 = none), voice 22 noise */
extern s32 g_SurfacePitch[5]; /* pitch by surface */
extern s32 g_SurfaceEffect[5]; /* effect by surface */
extern s32 g_BoardPitch;
extern s32 g_BoardVolume; /* loudness of the surface, smoothed */
extern s32 g_BoardSurface; /* surface */
extern s32 g_NoiseClock; /* brightness of the noise, 0-63 */
extern s32 g_NoiseVolume; /* loudness of the noise */
extern s32 g_EffectAddr;       /* effects in the sound memory */
extern s32 *g_EffectOffsets;      /* where each one is */

/* Start it, silent */
void BoardSound_Start(s32 unused, s32 kind) {
    SpuVoiceAttr attr;

    attr.volume.left = attr.volume.right = 0;
    attr.volmode.left = attr.volmode.right = 0;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = attr.dr = attr.sr = attr.rr = 0;
    attr.sl = 15;
    if (kind != 2) {
        attr.voice = 0x200000;
        attr.mask = 0xFF9F;
        attr.pitch = g_SurfacePitch[kind];
        attr.addr = g_EffectAddr + g_EffectOffsets[g_SurfaceEffect[kind]];
        SpuSetKeyOnWithAttr(&attr);
    }
    attr.voice = 0x400000;
    attr.mask = 0xFF0F;
    SpuSetVoiceAttr(&attr);
    SpuSetNoiseVoice(1, 0x400000);
    g_NoiseClock = 50;
    SpuSetNoiseClock(50);
    g_NoiseVolume = 0;
    SpuSetKey(1, 0x400000);
    g_BoardPitch = 0x5CE;
    g_BoardVolume = 0;
    g_BoardSurface = kind;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardSound_Start);
#endif
