/* for: bp free hp omt sbc1 tm */
#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80063460.inc"
#ifdef OVL_BP
extern void func_800850DC();
#elif !defined(OVL_SBC1) && !defined(OVL_TM)
extern void s_comb_80081270(s16 arg0);
#endif

void s_bp_800623D4(ShRace *race, s32 state, s32 demo, s32 half) {
    s_comb_80063460_start(race, state, demo, half);
#ifdef OVL_BP
    func_800850DC();
#elif !defined(OVL_SBC1) && !defined(OVL_TM)
    s_comb_80081270(demo == 0 ? 0 : sd_comb_8009A4FC == -1 ? -1 : 1);
#endif
    Speech_Clear();
    SoundQueue_Clear();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_800623D4);
#endif
