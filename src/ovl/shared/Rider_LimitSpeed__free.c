#ifdef NON_MATCHING
#include "ovl/shared/Rider_LimitSpeed.inc"

/* pad and scale are not used in this overlay */
void Rider_LimitSpeed(Rider *r, s32 air, s32 half, s32 quick, s32 pad, s32 scale) {
    Rider_SlowTo(r, air, half, quick, r->speeds.topSpeed);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LimitSpeed);
#endif
