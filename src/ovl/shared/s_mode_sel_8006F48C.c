/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern void s_mode_sel_8006F5D4();
extern char sd_mode_sel_80070450[];
extern u32 *sd_mode_sel_80070624;

/* Wait until the MDEC input is free; -1 (and a report) on timeout */
s32 s_mode_sel_8006F48C(void) {
    volatile s32 n = 0x100000;

    while (*sd_mode_sel_80070624 & 0x20000000) {
        if (--n == -1) {
            s_mode_sel_8006F5D4(sd_mode_sel_80070450);
            return -1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F48C);
#endif
