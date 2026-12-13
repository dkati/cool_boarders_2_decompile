#ifdef NON_MATCHING
/* The board on the ground: voice 21 plays the sound of the surface (kind; 2 = none), voice 22 noise */
extern s32 sd_comb_8009934C[5]; /* pitch by surface */
extern s32 sd_comb_80099360[5]; /* effect by surface */
extern s32 sd_comb_800A4D60;
extern s32 sd_comb_800A4D64; /* loudness of the surface, smoothed */
extern s32 sd_comb_800A4D68; /* surface */
extern s32 sd_comb_800A4D6C; /* brightness of the noise, 0-63 */
extern s32 sd_comb_800A4D70; /* loudness of the noise */
extern s32 D_80058F84;       /* effects in the sound memory */
extern s32 *D_80058F8C;      /* where each one is */

/* Start it, silent */
void s_comb_8007E048(s32 unused, s32 kind) {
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
        attr.pitch = sd_comb_8009934C[kind];
        attr.addr = D_80058F84 + D_80058F8C[sd_comb_80099360[kind]];
        SpuSetKeyOnWithAttr(&attr);
    }
    attr.voice = 0x400000;
    attr.mask = 0xFF0F;
    SpuSetVoiceAttr(&attr);
    SpuSetNoiseVoice(1, 0x400000);
    sd_comb_800A4D6C = 50;
    SpuSetNoiseClock(50);
    sd_comb_800A4D70 = 0;
    SpuSetKey(1, 0x400000);
    sd_comb_800A4D60 = 0x5CE;
    sd_comb_800A4D64 = 0;
    sd_comb_800A4D68 = kind;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E048);
#endif
