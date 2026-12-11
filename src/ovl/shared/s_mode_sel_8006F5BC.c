/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern u32 *sd_mode_sel_80070624; /* MDEC status register */

/* MDEC status */
u32 s_mode_sel_8006F5BC(void) {
    return *sd_mode_sel_80070624;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F5BC);
#endif
