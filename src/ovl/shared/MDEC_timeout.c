/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern int printf();
extern char g_MdecDmaFormat[];
extern char g_MdecStatusFormat[];
extern char g_MdecTimeoutFormat[];
extern u32 *g_MdecInAddress;
extern u32 *g_MdecInControl;
extern u32 *g_MdecOutAddress;
extern u32 *g_MdecOutControl;
extern u32 *g_MdecStatus;

#ifdef NON_MATCHING
/* MDEC timeout: print the state, then reset it */
s32 MDEC_timeout(char *what) {
    u32 st;

    printf(g_MdecTimeoutFormat, what);
    st = *g_MdecStatus;
    printf(g_MdecDmaFormat, (*g_MdecInControl >> 24) & 1, (*g_MdecOutControl >> 24) & 1,
           *g_MdecInAddress, *g_MdecOutAddress);
    printf(g_MdecStatusFormat, ~st >> 31, (st >> 30) & 1, (st >> 29) & 1, (st >> 28) & 1, (st >> 27) & 1,
           (st >> 25) & 1, (st >> 23) & 1);
    *g_MdecStatus = 0x80000000;
    *g_MdecInControl = 0;
    *g_MdecOutControl = 0;
    *g_MdecStatus = 0x60000000;
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_timeout);
#endif
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_timeout);
#endif
