extern s32 g_RacePads;
extern s32 g_PadUnplugged;
extern s32 g_OtherPadUnplugged;

void RacePads_Clear(void) {
    g_RacePads = 0;
    g_PadUnplugged = 0;
    g_OtherPadUnplugged = 0;
}
