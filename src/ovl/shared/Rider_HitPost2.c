/* for: bp hp omt sbc1 sbc2 tm */
extern s32 g_HitAngle;
extern void Rider_Bounce();
extern void SoundQueue_AddEffect();

#ifdef NON_MATCHING
#include "ovl/shared/Rider_HitPost.inc"

s32 Rider_HitPost2(u8 *r, s32 *from, s32 *to, s32 *at, u32 kind) {
    return Rider_HitPostCommon(r, r + RIDER_WHO - 0x491E, from, to, at, kind);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_HitPost2);
#endif
