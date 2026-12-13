#ifdef NON_MATCHING
/* Stop it */
void s_comb_8007E918(void) {
    sd_comb_8009C57C = -1;
    sd_comb_8009C580 = -1;
    sd_comb_8009C584 = 0;
    sd_comb_800A4D78 = 0;
    SpuSetKey(0, 0x100000);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E918);
#endif
