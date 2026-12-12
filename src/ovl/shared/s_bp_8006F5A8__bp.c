extern s32 D_8009EAC8[64];
extern s32 D_8009EAB4;
extern s32 D_8009EAB0;
extern s32 sd_comb_800A4BA4;
extern s32 s_bp_8006FF34();
extern void s_comb_800728EC();
extern void s_comb_80073254();
extern s32 s_comb_80095588(s16 x, s16 z);
extern void func_80016860();

#ifdef NON_MATCHING
#define WH_LATE -8
#define WH_POST s_bp_8006FF34
#define WH_SEEN D_8009EAC8
#define WH_DIST D_8009EAB4
#define WH_WAIT D_8009EAB0
#define WH_RUMBLE
#include "ovl/shared/s_comb_80070E10.inc"

s32 s_bp_8006F5A8(u8 *r, s32 *from, s32 *to, s32 h) {
    return s_comb_80070E10_hit(r, from, to, h);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8006F5A8);
#endif
