/* for: comb free hp sbc2 vs */
extern s32 g_SeenPosts[64];
extern s32 sd_comb_800A4B94;
extern s32 g_HitSoundWait;
extern s32 g_SeenPostCount;
#if OVL_RIDER == 0
#define WH_POST Rider_HitPost
#else
#define WH_POST Rider_HitPost2
#endif
extern s32 WH_POST();
extern void Rider_Bounce();
extern void Rider_SlideAlong();
extern s32 Vector_LengthRounded(s16 x, s16 z);

#ifdef NON_MATCHING
#define WH_LATE (RIDER_WHO - 0x491E)
#define WH_SEEN g_SeenPosts
#define WH_DIST sd_comb_800A4B94
#define WH_WAIT g_HitSoundWait
#include "ovl/shared/Rider_HitWalls.inc"

s32 Rider_HitWalls(u8 *r, s32 *from, s32 *to, s32 h) {
    return Rider_HitWallsCommon(r, from, to, h);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_HitWalls);
#endif
