/* for: ending main_sel mode_sel */
extern s16 g_PadSameFrames;   /* frames without a change */
extern u32 g_PadsPressed;   /* new presses, port 2 in the upper half */
extern u32 g_PadsRepeated;   /* the same, repeating while held */
extern u32 g_PadsHeld;   /* held buttons */
extern u16 g_Pad1Held, g_Pad2Held;   /* held, ports 1 and 2 */
extern u16 g_Pad1Repeated, g_Pad2Repeated;   /* repeating */
extern u16 g_Pad1Pressed, g_Pad2Pressed;   /* new presses */
#ifdef OVL_MODE_SEL
extern s16 g_NoPad2;             /* -1: no pad in port 2 */
#endif
extern u32 Pad_Read(s32 port, u8 *info);

#ifdef NON_MATCHING
/* Read both pads for the menus. After 9 frames without a change the held
   buttons repeat every frame. */
void Menu_ReadPads(void) {
    u32 held, pad;
    s32 n;

    held = Pad_Read(0, 0);
#ifndef OVL_ENDING
    if (held == 0xFFFF0000) {      /* no pad */
        held = 0;
    }
#endif
    pad = Pad_Read(1, 0);
#ifdef OVL_MODE_SEL
    g_NoPad2 = pad == 0xFFFF0000 ? -1 : 0;
#endif
    held += pad << 16;
    g_PadsPressed = g_PadsRepeated = (held ^ g_PadsHeld) & held;
    n = g_PadSameFrames;
    if (n >= 9) {
        g_PadsRepeated = held;
    } else {
        g_PadSameFrames = n + 1;
    }
    if (g_PadsHeld != held) {
        g_PadSameFrames = 0;
    }
    g_PadsHeld = held;
    g_Pad1Held = held;
    g_Pad2Held = held >> 16;
    g_Pad1Pressed = g_PadsPressed;
    g_Pad2Pressed = g_PadsPressed >> 16;
    g_Pad1Repeated = g_PadsRepeated;
    g_Pad2Repeated = g_PadsRepeated >> 16;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Menu_ReadPads);
#endif
