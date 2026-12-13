extern void Figure_Start();
extern void Parts_Init();
extern u8 *g_Animations; /* animations */
extern u8 *g_Animations2nd; /* the second set */
extern u8 *g_RiderModel; /* models */
extern u8 *g_RiderModel2nd;
extern s32 sd_comb_8009A3C4[12];
extern s32 sd_comb_8009A3F4[40];
extern u8 sd_comb_8009A494[101];

#ifdef NON_MATCHING
#include "ovl/shared/Figure_Init.inc"

/* Set up a figure with model `which` (Figure_InitWith) */
void Figure_Init(S80065428 *o, s32 pos, s32 which, s32 alt) {
    u8 *model = which == 0 ? g_RiderModel : which == 1 ? g_RiderModel2nd : NULL;

    Figure_InitWith(o, pos, model, alt, sd_comb_8009A3C4, sd_comb_8009A3F4, sd_comb_8009A494);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Init);
#endif
