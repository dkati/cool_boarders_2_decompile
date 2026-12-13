extern s32 sd_comb_800A4CB8;
extern s32 g_PadUnplugged;
extern s32 g_OtherPadUnplugged;

void RacePads_Clear(void) {
    sd_comb_800A4CB8 = 0;
    g_PadUnplugged = 0;
    g_OtherPadUnplugged = 0;
}
