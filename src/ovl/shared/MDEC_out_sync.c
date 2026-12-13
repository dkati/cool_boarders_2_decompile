/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern s32 MDEC_timeout();
extern char g_MdecOutSyncText[];
extern u32 *g_MdecOutControl;

/* Wait until the MDEC output is free; -1 (and a report) on timeout */
s32 MDEC_out_sync(void) {
    volatile s32 n = 0x100000;

    while (*g_MdecOutControl & 0x01000000) {
        if (--n == -1) {
            MDEC_timeout(g_MdecOutSyncText);
            return -1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_out_sync);
#endif
