/* for: bp omt tm */
#ifdef NON_MATCHING
#define CAMERA TrackCamera_Move2
#include "ovl/shared/track_camera.inc"
#undef CAMERA
#else
INCLUDE_ASM(OVL_ASM_DIR, TrackCamera_Move2);
#endif
