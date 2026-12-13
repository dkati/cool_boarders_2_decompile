/* for: comb sbc2 vs */
#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80063460.inc"

void s_comb_80063460(ShRace *race, s32 state, s32 demo, s32 half) {
    s_comb_80063460_start(race, state, demo, half);
    Speech_Clear();
    SoundQueue_Clear();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80063460);
#endif
