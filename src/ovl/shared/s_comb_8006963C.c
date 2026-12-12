/* for: comb vs */
typedef struct {
    s32 w[0x16];
} S8006963C;   /* one kept state, 0x58 bytes */
extern s32 s_comb_80065F5C();
extern void s_comb_80065968();
extern void s_comb_8007A218();

#ifdef NON_MATCHING
/* One frame of a rider past the finish: ride on until standing (t counts the
   frames without speed), from t = 0x1E stand in the stance pose. Keeps the
   pads for the replay and the last positions. Returns the new t. */
s32 s_comb_8006963C(u8 *r, s32 t) {
    s32 *pos = (s32 *)(r + 0x2C);
    s32 *old = (s32 *)(r + 0x84);
    s32 stood = *(s16 *)(r + 0x96);
    s32 keys = sd_comb_8009FF58[2] | sd_comb_8009FF58[6];
    s32 pose = *(s16 *)(r + 0xC54) + 0x24;
    s32 i, n;

    *(s32 *)(r + 0x28) = keys;
    if (t < 0x1E) {
        if (t == 0) {
            t = 1;
            *(s32 *)(r + 0x48E8) /= 2;
            *(s32 *)(r + 0x48F0) /= 2;
        }
        s_comb_80065F5C(r, 0, 0);
        if (stood == 0) {
            t++;
        }
    } else {
        s_comb_80065968(r + 0x1E4, pose, 2, 0);
        *(s32 *)(r + 0x6C4) = pose;
    }
#ifndef OVL_VS
    n = *(s16 *)(r + 0x3E);
    s_comb_8007A218(*(void **)(r + 0x4914), pos[0] - old[0], pos[1] - old[1], pos[2] - old[2], n <= 0 || n >= 3);
#endif
    n = *(s32 *)(r + 0xCBC);
    ++*(s32 *)(r + 0xCC0);
    if (n < 0x1D4C) {
        *(s32 *)(r + 0xCBC) = n + 1;
        *(s16 *)(r + 0xE20 + n * 2) = keys;
    }
    for (i = 1; i >= 0; i--) {
        *(S8006963C *)(r + 0x80 + i * 0x58) = *(S8006963C *)(r + 0x28 + i * 0x58);
    }
    return t;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006963C);
#endif
