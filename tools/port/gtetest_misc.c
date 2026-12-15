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

/* the depth of a rider's faces is for the PC's picture (gpu.c), which is not here */
void gpu_note_depth(u32 packet, const u32 *xy, const u16 *z, int n) { (void)packet, (void)xy, (void)z, (void)n; }
void gpu_depth_for(u32 packet) { (void)packet; }
