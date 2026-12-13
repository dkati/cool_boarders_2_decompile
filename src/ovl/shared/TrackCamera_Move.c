/* for: comb free hp vs */
#ifdef NON_MATCHING
#define CAMERA TrackCamera_Move
#include "ovl/shared/track_camera.inc"
#undef CAMERA
#else
INCLUDE_ASM(OVL_ASM_DIR, TrackCamera_Move);
#endif
