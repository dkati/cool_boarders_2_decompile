/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern s32 MDEC_out_sync();
extern u32 *sd_mode_sel_800705FC;
extern u32 *sd_mode_sel_80070600;
extern u32 *sd_mode_sel_80070604;
extern u32 *sd_mode_sel_80070628;

/* Start a DMA of n words from data to the MDEC */
void MDEC_out(u32 *data, u32 n) {
    MDEC_out_sync();
    *sd_mode_sel_80070628 |= 0x88;
    *sd_mode_sel_80070604 = 0;
    *sd_mode_sel_800705FC = (u32)data;
    *sd_mode_sel_80070600 = ((n >> 5) << 16) | 0x20;
    *sd_mode_sel_80070604 = 0x01000200;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MDEC_out);
#endif
