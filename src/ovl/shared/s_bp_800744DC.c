extern void *func_8001F1A0(u32 size);
extern SPRT *sd_comb_800A4D08;
extern DR_MODE *sd_comb_800A4D0C;

#ifdef NON_MATCHING
/* Room for the picture set */
s32 s_bp_800744DC(void) {
    sd_comb_800A4D08 = func_8001F1A0(0x168);
    if (sd_comb_800A4D08 == NULL) {
        return 0;
    }
    sd_comb_800A4D0C = func_8001F1A0(0xD8);
    return sd_comb_800A4D0C != NULL ? -1 : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_800744DC);
#endif
