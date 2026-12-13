extern s32 sd_comb_800A5D10;
extern void s_comb_800728EC();
extern void SoundQueue_AddEffect();

#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80071A38.inc"

s32 s_comb_80071A38(u8 *r, s32 *from, s32 *to, s32 *at, u32 kind) {
    return s_comb_80071A38_post(r, r, from, to, at, kind);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80071A38);
#endif
