#ifdef NON_MATCHING
/* Stop it */
void s_comb_8007E174(void) {
    SpuSetKey(0, 0x600000);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E174);
#endif
