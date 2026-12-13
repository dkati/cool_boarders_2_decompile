#ifdef NON_MATCHING
#include "ovl/shared/Rider_LimitSpeed.inc"

/* pad == -1: the computer's rider, faster while r + RIDER_BONUS counts down.
   scale: of the top speed, 0x1000 = 1 (0 = leave it) */
void Rider_LimitSpeed(Rider *r, s32 air, s32 half, s32 quick, s32 pad, s32 scale) {
    s32 top = r->speeds.topSpeed;
    s32 n = *(u16 *)&r->bonus;

    if (pad == -1 && n > 0) {
        *(u16 *)&r->bonus = n < 3 ? 0 : n - 3;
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
