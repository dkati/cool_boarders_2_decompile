/* for: bp comb free hp omt sbc1 vs */
#if defined(OVL_COMB) || defined(OVL_VS)
#define START_LIGHT sd_comb_800A5B18
#else
#define START_LIGHT sd_omt_8009BD3C
#endif
#if defined(OVL_COMB) || defined(OVL_HP)
#define START_VOICE 2          /* tune of the push, the next one follows */
#elif defined(OVL_FREE) || defined(OVL_BP)
#define START_VOICE 1
#elif defined(OVL_VS)
#define START_VOICE 0
#endif
#define START_POSE BY_RIDER(s_comb_8007379C, s_bp_80071D78, s_comb_8007379C, s_comb_8007379C)
#define START_TURN BY_RIDER(s_comb_80062CF8, s_bp_80061C88, s_bp_80061C88, s_bp_80061C88)
#define START_SPRAY BY_RIDER(s_comb_8005EDC4, s_bp_8005E700, s_bp_8005E700, s_bp_8005E700)
extern u16 sd_comb_8009FF6E;   /* buttons that switch sd_comb_800A5D3C */
extern u16 sd_comb_8009FF76;   /* start */
extern s16 START_LIGHT;
extern s32 sd_comb_800A5D3C;
extern u32 s_comb_80075A68(void);
extern s32 s_comb_80075AFC(u32 pad);
extern void SoundQueue_AddEffect();
extern void Speaker_Say();  /* start a tune */
extern void START_POSE(u8 *r, s32 pose, s32 a2, s32 from);
extern void s_comb_800809F4(s16 mode);
extern void s_comb_800966A8(SVECTOR *r);

#ifdef NON_MATCHING
/* The start of a run for one or two riders. mode 4 shows all of it: they wait
   up to 60 frames (Start skips this; not in COMB and VS), then push off; any
   other mode goes straight to the last 30 frames, in which the run begins. */
void s_omt_80071CD0(u8 *r, u8 *r2, s32 mode) {
    u32 pad = 0, last;
    s32 i, k, pose;
    s32 vx, vz;
    u8 *rr[2];

    rr[0] = r;
    rr[1] = r2;
    s_comb_8007ABC8(*(void **)(r + RO(0x4914)));
    if (r2 != 0) {
        s_comb_8007ABC8(*(void **)(r2 + RO(0x4914)));
    }
    if (mode == 4) {
#if !defined(OVL_COMB) && !defined(OVL_VS)
        u32 pad2 = 0, last2;

        for (i = 0; i < 60; i++) {
            last = pad;
            s_comb_8005B8D0();
            last2 = pad2;
            pad = s_comb_80075A68();
            pad2 = s_comb_80075AFC(pad);
            *(u32 *)(r + 0x28) = pad;
            if (((pad ^ last) & pad & sd_comb_8009FF76) || ((pad2 ^ last2) & pad2 & sd_comb_8009FF76)) {
                break;
            }
            if ((pad ^ last) & pad & (sd_comb_8009FF6E << 16)) {
                sd_comb_800A5D3C = ~sd_comb_800A5D3C;
            }
            for (k = 0; k < 2; k++) {
                if (rr[k] != 0) {
                    START_POSE(rr[k], 0x60, 1, 0);
                }
            }
            s_comb_8005D774(mode, mode, 0);
        }
#endif
        SoundQueue_AddEffect(0x10, 0x80);
#ifdef START_VOICE
        Speaker_Say(START_VOICE);
        *(s32 *)(r + 0x7C8) = 0;
#endif
        for (i = 0; i < 30; i++) {
            last = pad;
            s_comb_8005B8D0();
            pad = s_comb_80075A68();
            s_comb_80075AFC(pad);
            *(u32 *)(r + 0x28) = pad;
            if ((pad ^ last) & pad & (sd_comb_8009FF6E << 16)) {
                sd_comb_800A5D3C = ~sd_comb_800A5D3C;
            }
            for (k = 0; k < 2; k++) {
                if (rr[k] != 0) {
                    pose = *(s32 *)(rr[k] + RO(0xC58)) != 0 && sd_comb_800A5D5C->unk18 == 3 ? 0x63 : 0x61;
                    START_POSE(rr[k], pose, 1, 0);
                }
            }
            s_comb_8005D774(mode, mode, 0);
        }
        for (i = 0; i < 8; i++) {
            s_comb_8005B8D0();
            s_comb_8005D774(mode, mode, 0);
        }
        SoundQueue_AddEffect(0x19, 0x80);
#ifdef START_VOICE
        Speaker_Say(START_VOICE + 1);
#endif
    }
    s_comb_800809F4(START_LIGHT);
    s_comb_800966A8((SVECTOR *)(r + 0x1D8));
    START_TURN(r, 0);
    if (r2 != 0) {
        START_TURN(r2, 0);
    }
    for (i = 0; i < 30; i++) {
        last = pad;
        s_comb_8005B8D0();
        pad = s_comb_80075A68();
        s_comb_80075AFC(pad);
        *(u32 *)(r + 0x28) = pad;
        if ((pad ^ last) & pad & (sd_comb_8009FF6E << 16)) {
            sd_comb_800A5D3C = ~sd_comb_800A5D3C;
        }
        for (k = 0; k < 2; k++) {
            if (rr[k] != 0) {
                if (i < 20) {
                    pose = *(s32 *)(rr[k] + RO(0xC58)) != 0 && sd_comb_800A5D5C->unk18 == 3 ? 0x64 : 0x62;
                } else {
                    pose = *(s16 *)(rr[k] + RO(0xC54)) + 0x24;
                }
                START_POSE(rr[k], pose, 1, -1);
            }
        }
        vx = (*(s32 *)(r + RO(0x48E8)) >> 4) / 30 >> 6;
        vz = (*(s32 *)(r + RO(0x48F0)) >> 4) / 30 >> 6;
        START_SPRAY((void *)r, SquareRoot12(vx * vx + vz * vz) >> 12);
        s_comb_8005D774(mode, mode, 0);
    }
    s_comb_80075A48();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_omt_80071CD0);
#endif
#undef START_LIGHT
#undef START_VOICE
#undef START_POSE
#undef START_TURN
#undef START_SPRAY
