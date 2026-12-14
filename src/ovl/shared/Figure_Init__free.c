extern void Figure_Start();
extern void Parts_Init();
extern u8 *g_Animations; /* animations */
extern u8 *g_Animations2nd; /* the second set */
extern u8 *g_RiderModel; /* models */
extern u8 *g_RiderModel2nd;
extern u8 *g_RiderModelCopy;
extern u8 *g_RiderModelCopy2nd;
extern s32 g_FreePartNumbers[12];
extern s32 g_FreePartNumbers2nd[7];
extern u8 g_FreeAnimationOrder2nd[101];

#ifdef PORT /* port/rivals.c */
u8 *port_rival_copy(s32 player, u8 *copy);
#define COPY(player, copy) port_rival_copy(player, copy)
#else
#define COPY(player, copy) (copy)
#endif

#ifdef NON_MATCHING
#include "ovl/shared/Figure_Init.inc"

/* Set up a figure with model `which` (Figure_InitWith) */
void Figure_Init(Figure *o, void *pos, s32 which, s32 alt) {
    u8 *model = NULL;

    switch (which) {
    case 0:
        model = g_RiderModel;
        break;
    case 1:
        model = g_RiderModel2nd;
        break;
    case 2:
        model = COPY(0, g_RiderModelCopy);
        break;
    case 3:
        model = COPY(1, g_RiderModelCopy2nd);
        break;
    }
    Figure_InitWith(o, pos, model, alt, g_FreePartNumbers, g_FreePartNumbers2nd, g_FreeAnimationOrder2nd);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Init);
#endif
#undef COPY
