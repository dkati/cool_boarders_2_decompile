/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern u8 g_RacePadBuffers[]; /* pad buffers, 0x24 bytes each */
extern u32 Pad_Read();
extern s32 g_RacePads;
extern s32 g_PadUnplugged;
extern s32 g_OtherPadUnplugged;

#ifdef NON_MATCHING
/* Read both pads: buttons of pad 1 low, pad 2 high (also returned) */
u32 RacePads_Read(void) {
    u32 p1 = Pad_Read(0, g_RacePadBuffers);
    u32 p2 = Pad_Read(1, g_RacePadBuffers + 0x24);

    if (p1 & 0xFFFF0000) {
        g_PadUnplugged = -1;
    } else {
        g_PadUnplugged = 0;
    }
    g_OtherPadUnplugged = 0;
    g_RacePads = (p1 & 0xFFFF) | (p2 << 16);
    return g_RacePads;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RacePads_Read);
#endif
