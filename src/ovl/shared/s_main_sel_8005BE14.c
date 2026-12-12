/* for: ending main_sel mode_sel */
extern s16 sd_main_sel_8007AE28;   /* frames without a change */
extern u32 sd_main_sel_8007AE2C;   /* new presses, port 2 in the upper half */
extern u32 sd_main_sel_8007AE30;   /* the same, repeating while held */
extern u32 sd_main_sel_8007AE34;   /* held buttons */
extern u16 sd_main_sel_8007CDA6, sd_main_sel_8007CDA8;   /* held, ports 1 and 2 */
extern u16 sd_main_sel_8007CDAA, sd_main_sel_8007CDAC;   /* repeating */
extern u16 sd_main_sel_8007CDAE, sd_main_sel_8007CDB0;   /* new presses */
#ifdef OVL_MODE_SEL
extern s16 D_800714A0;             /* -1: no pad in port 2 */
#endif
extern u32 func_8001B320(s32 port, u8 *info);

#ifdef NON_MATCHING
/* Read both pads for the menus. After 9 frames without a change the held
   buttons repeat every frame. */
void s_main_sel_8005BE14(void) {
    u32 held, pad;
    s32 n;

    held = func_8001B320(0, 0);
#ifndef OVL_ENDING
    if (held == 0xFFFF0000) {      /* no pad */
        held = 0;
    }
#endif
    pad = func_8001B320(1, 0);
#ifdef OVL_MODE_SEL
    D_800714A0 = pad == 0xFFFF0000 ? -1 : 0;
#endif
    held += pad << 16;
    sd_main_sel_8007AE2C = sd_main_sel_8007AE30 = (held ^ sd_main_sel_8007AE34) & held;
    n = sd_main_sel_8007AE28;
    if (n >= 9) {
        sd_main_sel_8007AE30 = held;
    } else {
        sd_main_sel_8007AE28 = n + 1;
    }
    if (sd_main_sel_8007AE34 != held) {
        sd_main_sel_8007AE28 = 0;
    }
    sd_main_sel_8007AE34 = held;
    sd_main_sel_8007CDA6 = held;
    sd_main_sel_8007CDA8 = held >> 16;
    sd_main_sel_8007CDAE = sd_main_sel_8007AE2C;
    sd_main_sel_8007CDB0 = sd_main_sel_8007AE2C >> 16;
    sd_main_sel_8007CDAA = sd_main_sel_8007AE30;
    sd_main_sel_8007CDAC = sd_main_sel_8007AE30 >> 16;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_8005BE14);
#endif
