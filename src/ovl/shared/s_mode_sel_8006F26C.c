/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern int printf();
extern void s_mode_sel_8006F368();
extern char sd_mode_sel_80070434[];
extern u32 sd_mode_sel_800704E8[];
extern u32 sd_mode_sel_8007056C[];
extern u32 *sd_mode_sel_800705F8;
extern u32 *sd_mode_sel_80070604;
extern u32 *sd_mode_sel_80070624;

#ifdef NON_MATCHING
/* Reset the MDEC (mode 0 also loads the default tables) */
void s_mode_sel_8006F26C(s32 mode) {
    switch (mode) {
    case 0:
        *sd_mode_sel_80070624 = 0x80000000;
        *sd_mode_sel_800705F8 = 0;
        *sd_mode_sel_80070604 = 0;
        *sd_mode_sel_80070624 = 0x60000000;
        s_mode_sel_8006F368(sd_mode_sel_800704E8, 0x20);
        s_mode_sel_8006F368(sd_mode_sel_8007056C, 0x20);
        break;
    case 1:
        *sd_mode_sel_80070624 = 0x80000000;
        *sd_mode_sel_800705F8 = 0;
        *sd_mode_sel_80070604 = 0;
        *sd_mode_sel_80070624 = 0x60000000;
        break;
    default:
        printf(sd_mode_sel_80070434, mode);
        break;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F26C);
#endif
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F26C);
#endif
