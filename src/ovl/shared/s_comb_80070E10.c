/* for: comb free hp sbc2 vs */
extern s32 sd_comb_800A4BA8[64];
extern s32 sd_comb_800A4B94;
extern s32 sd_comb_800A4B90;
extern s32 sd_comb_800A4BA4;
#if OVL_RIDER == 0
#define WH_POST s_comb_80071A38
#else
#define WH_POST s_bp_8006FF34
#endif
extern s32 WH_POST();
extern void s_comb_800728EC();
extern void s_comb_80073254();
extern s32 s_comb_80095588(s16 x, s16 z);

#ifdef NON_MATCHING
#define WH_LATE (RO(0x491E) - 0x491E)
#define WH_SEEN sd_comb_800A4BA8
#define WH_DIST sd_comb_800A4B94
#define WH_WAIT sd_comb_800A4B90
#include "ovl/shared/s_comb_80070E10.inc"

s32 s_comb_80070E10(u8 *r, s32 *from, s32 *to, s32 h) {
    return s_comb_80070E10_hit(r, from, to, h);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80070E10);
#endif
