extern s32 g_HitSoundWait; /* frames until the next hit sound */
extern s32 sd_comb_800A4B98;
extern s32 g_HitAngle;
extern void Rider_Cry2();
extern void SoundQueue_AddEffect();

#ifdef NON_MATCHING
#define HIT_WAIT g_HitSoundWait
#define HIT_YELL 0x2B
#define HIT_CRY Rider_Cry2
#define HIT_SOUND5 (g_Race->course == 5 ? 0x1E : 0xB)
#define HIT_SOUND3 0xB
#include "ovl/shared/Rider_Bounce.inc"

void Rider_Bounce(u8 *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    Rider_BounceCommon(r, r - 8, r - 8, dir, nrm, kind);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Bounce);
#endif
