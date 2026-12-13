extern s32 g_WallsMissed;
extern s16 g_PipeSlideTalks[3];
extern s16 g_PipeWall;
extern void Speech_Clear(void);
extern void Speech_Say();

#ifdef NON_MATCHING
/* The first touch: stop the voice and say one of three things */
static void Rider_SlideBegins(Rider *r) {
    s32 k;

    r->inJump = -1;
    r->slideWait = 15;
    Speech_Clear();
    SpuSetKey(0, 0x20000);
    k = rand() % 3;
    if (r->who == 0) {
        Speech_Say(g_PipeSlideTalks[k]);
    }
}

#define SLIDE_FIRST Rider_SlideBegins(r);
#include "ovl/shared/Rider_SlideAlong.inc"

void Rider_SlideAlong(Rider *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    Rider_SlideAlongCommon(r, dir, nrm);
    g_PipeWall = kind != 0x4C;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SlideAlong);
#endif
