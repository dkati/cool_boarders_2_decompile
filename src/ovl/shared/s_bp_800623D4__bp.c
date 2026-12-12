#ifdef NON_MATCHING
#define RS_SET sd_bp_8009FC88
#define RS_B18 D_8009FA50
#define RS_TMD D_8009EA38
#define RS_LOADED D_80097B38
#define RS_OPEN func_8005AF34
#define RS_START s_bp_80073204
#define RS_WALLS func_8006F454
#define RS_RIDERS 1
#define RS_NAME 0xCBC
extern void func_800850DC();
#include "ovl/shared/s_comb_80063460.inc"

void s_bp_800623D4(ShRace *race, s32 state, s32 demo, s32 half) {
    s_comb_80063460_start(race, state, demo, half);
    func_800850DC();
    func_800166A4();
    func_80016804();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_800623D4);
#endif
