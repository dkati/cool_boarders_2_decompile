extern void *func_8001F1A0(u32 size);
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
extern u8 *sd_free_800A296C;
extern u8 *sd_free_800A2970;

#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80063D2C.inc"

/* The same, and a copy of both rider models for the second player */
s32 s_comb_80063D2C(void) {
    if (s_comb_80063D2C_rooms(&sd_comb_800A5B04, &sd_comb_800A5D18) == 0) {
        return 0;
    }
    sd_free_800A296C = func_8001F1A0(0xABE0);
    sd_free_800A2970 = func_8001F1A0(0xABE0);
    memcpy(sd_free_800A296C, sd_comb_800A4AB0, 0xABE0);
    memcpy(sd_free_800A2970, sd_comb_800A4AB8, 0xABE0);
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80063D2C);
#endif
