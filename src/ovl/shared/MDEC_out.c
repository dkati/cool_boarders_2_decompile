/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern s32 MDEC_out_sync();
extern u32 *g_MdecOutAddress;
extern u32 *g_MdecOutSize;
extern u32 *g_MdecOutControl;
extern u32 *g_DmaPriorities;

/* Start a DMA of n words from data to the MDEC */
void MDEC_out(u32 *data, u32 n) {
    MDEC_out_sync();
    *g_DmaPriorities |= 0x88;
    *g_MdecOutControl = 0;
    *g_MdecOutAddress = (u32)data;
    *g_MdecOutSize = ((n >> 5) << 16) | 0x20;
    *g_MdecOutControl = 0x01000200;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_out);
#endif
