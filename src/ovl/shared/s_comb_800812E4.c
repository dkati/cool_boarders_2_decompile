/* for: comb free hp vs */
#ifdef NON_MATCHING
#define CAMERA s_comb_800812E4
#include "ovl/shared/track_camera.inc"
#undef CAMERA
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800812E4);
#endif
