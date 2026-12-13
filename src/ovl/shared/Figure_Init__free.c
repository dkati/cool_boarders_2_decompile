extern void Figure_Start();
extern void Parts_Init();
extern u8 *g_Animations; /* animations */
extern u8 *g_Animations2nd; /* the second set */
extern u8 *g_RiderModel; /* models */
extern u8 *g_RiderModel2nd;
extern u8 *g_RiderModelCopy;
extern u8 *g_RiderModelCopy2nd;
extern s32 sd_free_800982A8[12];
extern s32 sd_free_800982D8[40];
extern u8 sd_free_80098378[101];

#ifdef NON_MATCHING
#include "ovl/shared/Figure_Init.inc"

/* Set up a figure with model `which` (Figure_InitWith) */
void Figure_Init(S80065428 *o, s32 pos, s32 which, s32 alt) {
    u8 *model = NULL;

    switch (which) {
    case 0:
        model = g_RiderModel;
        break;
    case 1:
        model = g_RiderModel2nd;
        break;
    case 2:
        model = g_RiderModelCopy;
        break;
    case 3:
        model = g_RiderModelCopy2nd;
        break;
    }
    Figure_InitWith(o, pos, model, alt, sd_free_800982A8, sd_free_800982D8, sd_free_80098378);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Init);
#endif
