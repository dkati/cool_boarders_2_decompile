/* for: comb sbc2 vs */
#ifdef NON_MATCHING
#include "ovl/shared/Race_Start.inc"

void Race_Start(ShRace *race, s32 state, s32 demo, s32 half) {
    Race_StartCommon(race, state, demo, half);
    Speech_Clear();
    SoundQueue_Clear();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_Start);
#endif
