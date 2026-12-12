/* for: bp omt tm */
#ifdef NON_MATCHING
#define CAMERA s_bp_8007F4C8
#include "ovl/shared/track_camera.inc"
#undef CAMERA
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8007F4C8);
#endif
