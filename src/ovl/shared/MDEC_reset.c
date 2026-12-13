/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern int printf();
extern void MDEC_in();
extern char g_MdecBadOptionText[];
extern u32 g_MdecQuantCommand[];
extern u32 g_MdecDctCommand[];
extern u32 *g_MdecInControl;
extern u32 *g_MdecOutControl;
extern u32 *g_MdecStatus;

#ifdef NON_MATCHING
/* Reset the MDEC (mode 0 also loads the default tables) */
void MDEC_reset(s32 mode) {
    switch (mode) {
    case 0:
        *g_MdecStatus = 0x80000000;
        *g_MdecInControl = 0;
        *g_MdecOutControl = 0;
        *g_MdecStatus = 0x60000000;
        MDEC_in(g_MdecQuantCommand, 0x20);
        MDEC_in(g_MdecDctCommand, 0x20);
        break;
    case 1:
        *g_MdecStatus = 0x80000000;
        *g_MdecInControl = 0;
        *g_MdecOutControl = 0;
        *g_MdecStatus = 0x60000000;
        break;
    default:
        printf(g_MdecBadOptionText, mode);
        break;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_reset);
#endif
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_reset);
#endif
