/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern s32 MDEC_in_sync();
extern u32 *g_MdecInAddress;
extern u32 *g_MdecInSize;
extern u32 *g_MdecInControl;
extern u32 *g_MdecCommand;
extern u32 *g_DmaPriorities;

/* Send a command and its n words of data to the MDEC by DMA */
void MDEC_in(u32 *data, u32 n) {
    MDEC_in_sync();
    *g_DmaPriorities |= 0x88;
    *g_MdecInAddress = (u32)(data + 1);
    *g_MdecInSize = ((n >> 5) << 16) | 0x20;
    *g_MdecCommand = *data;
    *g_MdecInControl = 0x01000201;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_in);
#endif
