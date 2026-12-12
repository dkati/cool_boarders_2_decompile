extern void s_comb_80065428();
extern void s_comb_80096FA8();
extern u8 *sd_comb_800A4A98; /* animations */
extern u8 *sd_comb_800A4A9C; /* the second set */
extern u8 *sd_comb_800A4AB0; /* models */
extern u8 *sd_comb_800A4AB8;
extern s32 sd_comb_8009A3C4[12];
extern s32 sd_comb_8009A3F4[40];
extern u8 sd_comb_8009A494[101];

#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80065278.inc"

/* Set up a figure with model `which` (s_comb_80065278_set) */
void s_comb_80065278(S80065428 *o, s32 pos, s32 which, s32 alt) {
    u8 *model = which == 0 ? sd_comb_800A4AB0 : which == 1 ? sd_comb_800A4AB8 : NULL;

    s_comb_80065278_set(o, pos, model, alt, sd_comb_8009A3C4, sd_comb_8009A3F4, sd_comb_8009A494);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80065278);
#endif
