#ifdef NON_MATCHING
extern s32 sd_comb_80099374[5]; /* how much speed brightens the noise, by surface */
extern s32 sd_comb_80099388[5]; /* its brightness when slow */
extern s32 sd_comb_8009939C[5]; /* loudness of the noise */
extern s32 sd_comb_800993B0[5]; /* loudness of the surface */
extern u16 D_800478D0;          /* paused */
extern s16 D_80057FBC;          /* volume of effects */
extern s32 rsin();

/* Once a picture: the sound follows the speed, how far the board is across (angle), whether it is on
   the ground, and the surface; `more`: 7/4 as loud */
s32 s_comb_8007E198(s32 speed, s32 angle, s32 ground, s32 kind, s32 more) {
    SpuVoiceAttr attr;
    s32 across = (s16)angle;
    s32 effects = (u8)D_80057FBC;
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
        sd_comb_800A4D64 = (sd_comb_800A4D64 + loud) / 2;
    } else {
        sd_comb_800A4D64 -= sd_comb_800A4D64 / 4;
        if (sd_comb_800A4D64 < 0) {
            sd_comb_800A4D64 = 0;
        }
    }

    attr.voice = 0x200000;
    attr.pitch = sd_comb_8009934C[kind];
    v = D_800478D0 == 0 ? effects * (sd_comb_800A4D64 * sd_comb_800993B0[kind]) >> 12 : 0;
    attr.volume.left = attr.volume.right = v < 0x4000 ? v : 0x3FFF;
    if (kind == sd_comb_800A4D68) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH;
        SpuSetVoiceAttr(&attr);
    } else {
        SpuSetKey(0, 0x200000);
        if (kind != 2) {
            attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
            attr.addr = D_80058F84 + D_80058F8C[sd_comb_80099360[kind]];
            SpuSetKeyOnWithAttr(&attr);
        }
        sd_comb_800A4D68 = kind;
    }

    if (ground) {
        v = speed * 4 + (((rsin((s16)across) >> 5) + 16) * speed >> 4);
        if (more) {
            v = v * 7 / 4;
        }
        sd_comb_800A4D70 = (sd_comb_800A4D70 * 3 + v) / 4;
    } else {
        sd_comb_800A4D70 -= sd_comb_800A4D70 / 4;
    }
    sd_comb_800A4D6C = (sd_comb_800A4D6C + sd_comb_80099388[kind] + speed * sd_comb_80099374[kind] / 224) / 2;
    attr.voice = 0x400000;
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    v = D_800478D0 == 0 ? effects * (sd_comb_800A4D70 * sd_comb_8009939C[kind]) >> 13 : 0;
    attr.volume.left = attr.volume.right = v < 0x4000 ? v : 0x3FFF;
    SpuSetVoiceAttr(&attr);
    SpuSetNoiseClock(sd_comb_800A4D6C);
    return loud;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E198);
#endif
