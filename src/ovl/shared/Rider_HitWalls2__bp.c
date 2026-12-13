extern s32 g_SeenPosts[64];
extern s32 sd_comb_800A4B94;
extern s32 g_HitSoundWait;
extern s32 g_SeenPostCount;
extern s32 Rider_HitPost2();
extern void Rider_Bounce();
extern void Rider_SlideAlong();
extern s32 Vector_LengthRounded(s16 x, s16 z);
extern void SoundQueue_AddEffect();

#ifdef NON_MATCHING
#define WH_LATE -8
#define WH_POST Rider_HitPost2
#define WH_SEEN g_SeenPosts
#define WH_DIST sd_comb_800A4B94
#define WH_WAIT g_HitSoundWait
#define WH_SOUND
#include "ovl/shared/Rider_HitWalls.inc"

s32 Rider_HitWalls2(u8 *r, s32 *from, s32 *to, s32 h) {
    return Rider_HitWallsCommon(r, from, to, h);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_HitWalls2);
#endif
