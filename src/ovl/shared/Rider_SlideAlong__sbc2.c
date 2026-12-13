extern s32 sd_comb_800A4B98;

#ifdef NON_MATCHING
#define SLIDE_FIRST 
#include "ovl/shared/Rider_SlideAlong.inc"

void Rider_SlideAlong(u8 *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    Rider_SlideAlongCommon(r, r + 8, dir, nrm);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SlideAlong);
#endif
