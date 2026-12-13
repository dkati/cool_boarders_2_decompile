extern void Figure_Start();
extern void Parts_Init();
extern u8 *g_Animations; /* animations */
extern u8 *g_Animations2nd; /* the second set */
extern u8 *g_RiderModel; /* models */
extern u8 *g_RiderModel2nd;
extern s32 g_FigurePartNumbers[12];
extern s32 g_FigurePartNumbers2nd[7];
extern u8 g_AnimationOrder2nd[101];

#ifdef NON_MATCHING
#include "ovl/shared/Figure_Init.inc"

/* Set up a figure with model `which` (Figure_InitWith) */
void Figure_Init(S80065428 *o, void *pos, s32 which, s32 alt) {
    u8 *model = which == 0 ? g_RiderModel : which == 1 ? g_RiderModel2nd : NULL;

    Figure_InitWith(o, pos, model, alt, g_FigurePartNumbers, g_FigurePartNumbers2nd, g_AnimationOrder2nd);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Init);
#endif
