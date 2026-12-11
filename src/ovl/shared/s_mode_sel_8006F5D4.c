/* Touches the MDEC/DMA registers (0x1F80xxxx): in the PC port only the
   recompiled original code reaches the emulated hardware, so it keeps that. */
#ifndef PORT
extern int printf();
extern char sd_mode_sel_80070470[];
extern char sd_mode_sel_80070498[];
extern char sd_mode_sel_800704D0[];
extern u32 *sd_mode_sel_800705F0;
extern u32 *sd_mode_sel_800705F8;
extern u32 *sd_mode_sel_800705FC;
extern u32 *sd_mode_sel_80070604;
extern u32 *sd_mode_sel_80070624;

#ifdef NON_MATCHING
/* MDEC timeout: print the state, then reset it */
s32 s_mode_sel_8006F5D4(char *what) {
    u32 st;

    printf(sd_mode_sel_800704D0, what);
    st = *sd_mode_sel_80070624;
    printf(sd_mode_sel_80070470, (*sd_mode_sel_800705F8 >> 24) & 1, (*sd_mode_sel_80070604 >> 24) & 1,
           *sd_mode_sel_800705F0, *sd_mode_sel_800705FC);
    printf(sd_mode_sel_80070498, ~st >> 31, (st >> 30) & 1, (st >> 29) & 1, (st >> 28) & 1, (st >> 27) & 1,
           (st >> 25) & 1, (st >> 23) & 1);
    *sd_mode_sel_80070624 = 0x80000000;
    *sd_mode_sel_800705F8 = 0;
    *sd_mode_sel_80070604 = 0;
    *sd_mode_sel_80070624 = 0x60000000;
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F5D4);
#endif
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F5D4);
#endif
