/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern s32 s_mode_sel_8006F48C();
extern u32 *sd_mode_sel_800705F0;
extern u32 *sd_mode_sel_800705F4;
extern u32 *sd_mode_sel_800705F8;
extern u32 *sd_mode_sel_80070620;
extern u32 *sd_mode_sel_80070628;

/* Send a command and its n words of data to the MDEC by DMA */
void s_mode_sel_8006F368(u32 *data, u32 n) {
    s_mode_sel_8006F48C();
    *sd_mode_sel_80070628 |= 0x88;
    *sd_mode_sel_800705F0 = (u32)(data + 1);
    *sd_mode_sel_800705F4 = ((n >> 5) << 16) | 0x20;
    *sd_mode_sel_80070620 = *data;
    *sd_mode_sel_800705F8 = 0x01000201;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F368);
#endif
