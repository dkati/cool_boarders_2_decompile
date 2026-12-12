#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80062694.inc"

/* pad == -1: the computer's rider, faster while r + 0x76C counts down.
   scale: of the top speed, 0x1000 = 1 (0 = leave it) */
void s_comb_80062694(u8 *r, s32 air, s32 half, s32 quick, s32 pad, s32 scale) {
    s32 top = *(s32 *)(r + 0x6FC);
    s32 n = *(u16 *)(r + 0x76C);

    if (pad == -1 && n > 0) {
        *(u16 *)(r + 0x76C) = n < 3 ? 0 : n - 3;
        if (top < 0x2E035) {
            top = 0x2E035;
        }
    }
    if (scale != 0) {
        top = top * scale / 0x1000;
    }
    s_comb_80062694_limit(r, air, half, quick, top);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80062694);
#endif
