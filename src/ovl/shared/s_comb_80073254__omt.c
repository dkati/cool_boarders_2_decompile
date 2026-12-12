extern s32 sd_comb_800A4B98;

#ifdef NON_MATCHING
#define SLIDE_FIRST *(s32 *)(r + 0x884) = -1; *(s16 *)(r + 0x772) = 15;
#include "ovl/shared/s_comb_80073254.inc"

void s_comb_80073254(u8 *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    s_comb_80073254_slide(r, r - 8, dir, nrm);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80073254);
#endif
