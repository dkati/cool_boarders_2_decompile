#ifdef NON_MATCHING
#include "ovl/shared/Rider_LimitSpeed.inc"

/* pad and scale are not used in this overlay */
void Rider_LimitSpeed(u8 *r, s32 air, s32 half, s32 quick, s32 pad, s32 scale) {
    Rider_SlowTo(r, air, half, quick, *(s32 *)(r + RIDER_TOP_SPEED));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LimitSpeed);
#endif
