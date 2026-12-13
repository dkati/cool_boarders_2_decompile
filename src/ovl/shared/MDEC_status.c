/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern u32 *g_MdecStatus;

/* MDEC status */
u32 MDEC_status(void) {
    return *g_MdecStatus;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_status);
#endif
