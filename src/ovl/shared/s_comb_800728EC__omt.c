extern s32 sd_comb_800A4B90; /* frames until the next hit sound */
extern s32 sd_comb_800A4B98;
extern s32 sd_comb_800A5D10;
extern void s_omt_80068C64();
extern void SoundQueue_AddEffect();

#ifdef NON_MATCHING
#define HIT_WAIT sd_comb_800A4B90
#define HIT_YELL 0x2B
#define HIT_CRY s_omt_80068C64
#define HIT_SOUND5 (sd_comb_800A5D5C->unk14 == 5 ? 0x1E : 0xB)
#define HIT_SOUND3 0xB
#include "ovl/shared/s_comb_800728EC.inc"

void s_comb_800728EC(u8 *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    s_comb_800728EC_hit(r, r - 8, r - 8, dir, nrm, kind);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800728EC);
#endif
