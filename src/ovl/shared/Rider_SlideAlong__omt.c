extern s32 g_WallsMissed;

#ifdef NON_MATCHING
#define SLIDE_FIRST r->inJump = -1; r->slideWait = 15;
#include "ovl/shared/Rider_SlideAlong.inc"

void Rider_SlideAlong(Rider *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    Rider_SlideAlongCommon(r, dir, nrm);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SlideAlong);
#endif
