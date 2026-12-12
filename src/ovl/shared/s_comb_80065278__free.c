extern void s_comb_80065428();
extern void s_comb_80096FA8();
extern u8 *sd_comb_800A4A98; /* animations */
extern u8 *sd_comb_800A4A9C; /* the second set */
extern u8 *sd_comb_800A4AB0; /* models */
extern u8 *sd_comb_800A4AB8;
extern u8 *sd_free_800A296C;
extern u8 *sd_free_800A2970;
extern s32 sd_free_800982A8[12];
extern s32 sd_free_800982D8[40];
extern u8 sd_free_80098378[101];

#ifdef NON_MATCHING
#include "ovl/shared/s_comb_80065278.inc"

/* Set up a figure with model `which` (s_comb_80065278_set) */
void s_comb_80065278(S80065428 *o, s32 pos, s32 which, s32 alt) {
    u8 *model = NULL;

    switch (which) {
    case 0:
        model = sd_comb_800A4AB0;
        break;
    case 1:
        model = sd_comb_800A4AB8;
        break;
    case 2:
        model = sd_free_800A296C;
        break;
    case 3:
        model = sd_free_800A2970;
        break;
    }
    s_comb_80065278_set(o, pos, model, alt, sd_free_800982A8, sd_free_800982D8, sd_free_80098378);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80065278);
#endif
