/* For gtetest: the small functions of libgpu.c, cdrom.c and bios.c, under their own names. The
 * rest of those files is renamed here, because the tester has its own versions of some of them. */
#define ovr_ClearOTagR x_ClearOTagR
#define ovr_ResetGraph x_ResetGraph
#define ovr_PutDrawEnv x_PutDrawEnv
#define ovr_PutDispEnv x_PutDispEnv
#define ovr_SetDispMask x_SetDispMask
#define ovr_DrawOTag x_DrawOTag
#define ovr_GetGraphType x_GetGraphType
#include "../../port/libgpu.c"
#undef ARG
#undef RET
#undef RECT
#include "../../port/cdrom.c"
#undef RAW
#define events bios_events
#include "../../port/bios.c"
