#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80062694.inc"

/* pad and scale are not used in this overlay */
void s_comb_80062694(u8 *r, s32 air, s32 half, s32 quick, s32 pad, s32 scale) {
    s_comb_80062694_limit(r, air, half, quick, *(s32 *)(r + 0x6FC));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80062694);
#endif
