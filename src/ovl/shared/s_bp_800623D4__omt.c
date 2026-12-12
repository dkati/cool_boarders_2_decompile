#ifdef NON_MATCHING
#define RS_SET sd_bp_8009FC88
#define RS_B18 sd_omt_8009BD3C
#define RS_TMD sd_hp_8009A860
#define RS_LOADED sd_comb_8009A490
#define RS_OPEN s_comb_8005AF30
#define RS_START s_bp_80073204
#define RS_WALLS s_comb_80070CC4
#define RS_RIDERS 1
#define RS_NAME 0xCBC
extern void s_comb_80081270(s16 arg0);
#include "ovl/shared/s_comb_80063460.inc"

void s_bp_800623D4(ShRace *race, s32 state, s32 demo, s32 half) {
    s_comb_80063460_start(race, state, demo, half);
    s_comb_80081270(demo == 0 ? 0 : sd_comb_8009A4FC == -1 ? -1 : 1);
    func_800166A4();
    func_80016804();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_800623D4);
#endif
