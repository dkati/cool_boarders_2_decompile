extern s32 g_WallsMissed;
extern s16 g_PipeSlideTalks[3];
extern s16 g_PipeWall;
extern void Speech_Clear(void);
extern void Speech_Say();

#ifdef NON_MATCHING
/* The first touch: stop the voice and say one of three things */
static void Rider_SlideBegins(u8 *r, u8 *late) {
    s32 k;

    *(s32 *)(r + RIDER_IN_JUMP) = -1;
    *(s16 *)(r + RIDER_SLIDE_WAIT) = 15;
    Speech_Clear();
    SpuSetKey(0, 0x20000);
    k = rand() % 3;
    if (late[0x491E] == 0) {
        Speech_Say(g_PipeSlideTalks[k]);
    }
}

#define SLIDE_FIRST Rider_SlideBegins(r, late);
#include "ovl/shared/Rider_SlideAlong.inc"

void Rider_SlideAlong(u8 *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    Rider_SlideAlongCommon(r, r + 0x960, dir, nrm);
    g_PipeWall = kind != 0x4C;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SlideAlong);
#endif
