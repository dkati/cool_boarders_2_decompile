/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern void s_mode_sel_8006F5D4();
extern char sd_mode_sel_80070460[];
extern u32 *sd_mode_sel_80070604;

/* Wait until the MDEC output is free; -1 (and a report) on timeout */
s32 s_mode_sel_8006F524(void) {
    volatile s32 n = 0x100000;

    while (*sd_mode_sel_80070604 & 0x01000000) {
        if (--n == -1) {
            s_mode_sel_8006F5D4(sd_mode_sel_80070460);
            return -1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F524);
#endif
