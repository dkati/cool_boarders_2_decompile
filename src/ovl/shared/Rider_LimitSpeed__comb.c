#ifdef NON_MATCHING
#include "ovl/shared/Rider_LimitSpeed.inc"

/* pad == -1: the computer's rider, faster while r + RIDER_BONUS counts down.
   scale: of the top speed, 0x1000 = 1 (0 = leave it) */
void Rider_LimitSpeed(u8 *r, s32 air, s32 half, s32 quick, s32 pad, s32 scale) {
    s32 top = *(s32 *)(r + RIDER_TOP_SPEED);
    s32 n = *(u16 *)(r + RIDER_BONUS);

    if (pad == -1 && n > 0) {
        *(u16 *)(r + RIDER_BONUS) = n < 3 ? 0 : n - 3;
        if (top < 0x2E035) {
            top = 0x2E035;
        }
    }
    if (scale != 0) {
        top = top * scale / 0x1000;
    }
    Rider_SlowTo(r, air, half, quick, top);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LimitSpeed);
#endif
