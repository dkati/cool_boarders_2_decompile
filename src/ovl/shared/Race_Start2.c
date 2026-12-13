/* for: bp free hp omt sbc1 tm */
#ifdef NON_MATCHING
#include "ovl/shared/Race_Start.inc"
#ifdef OVL_BP
extern void func_800850DC();
#elif !defined(OVL_SBC1) && !defined(OVL_TM)
extern void s_comb_80081270(s16 arg0);
#endif

void Race_Start2(ShRace *race, s32 state, s32 demo, s32 half) {
    Race_StartCommon(race, state, demo, half);
#ifdef OVL_BP
    func_800850DC();
#elif !defined(OVL_SBC1) && !defined(OVL_TM)
    s_comb_80081270(demo == 0 ? 0 : g_Mirrored == -1 ? -1 : 1);
#endif
    Speech_Clear();
    SoundQueue_Clear();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_Start2);
#endif
