/* For gtetest: the small functions of libgpu.c, cdrom.c and bios.c, under their own names. The
 * rest of those files is renamed here, because the tester has its own versions of some of them. */
#define pc_ClearOTagR x_ClearOTagR
#define pc_ResetGraph x_ResetGraph
#define pc_PutDrawEnv x_PutDrawEnv
#define pc_PutDispEnv x_PutDispEnv
#define pc_SetDispMask x_SetDispMask
#define pc_DrawOTag x_DrawOTag
#define pc_GetGraphType x_GetGraphType
#include "lib.h"
#include "../../port/libgpu.c"
#include "../../port/cdrom.c"
#undef RAW
#define events bios_events
#include "../../port/bios.c"

/* the other editions' discs (killing_session.c) are not here */
const char *ks_name(const char *name) { (void)name; return NULL; }
