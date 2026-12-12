extern void *func_8001F1A0(u32 size);
extern void *D_800A5B04;
extern void *D_800A5D18;

#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80063D2C.inc"

s32 s_comb_80063D2C(void) {
    return s_comb_80063D2C_rooms(&D_800A5B04, &D_800A5D18);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80063D2C);
#endif
