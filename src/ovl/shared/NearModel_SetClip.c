#include "ovl/shared/view_width.h"
extern u8 g_ClipWork[];
extern s32 g_NearestDrawn;
extern s32 sd_comb_800A5ED8;
extern s32 g_ClipLeft;
extern s32 g_ClipTop;
extern s32 g_ClipRight;
extern s32 g_ClipBottom;

/* Set up the screen clip rectangle around the geometry offset */
void NearModel_SetClip(s32 a0, s32 a1) {
    long ox, oy;
    s32 hw, hh;

    g_NearestDrawn = a0;
    sd_comb_800A5ED8 = a1;
    ReadGeomOffset(&ox, &oy);
    hw = VIEW_WIDTH / 2;
    g_ClipLeft = ox - hw;
    g_ClipRight = ox + hw;
    hh = g_ScreenHeight / 2;
    g_ClipTop = oy - hh;
    g_ClipBottom = oy + hh;
    InitClip(g_ClipWork, VIEW_WIDTH, g_ScreenHeight, ReadGeomScreen(), 0, 0x7FFF);
}
