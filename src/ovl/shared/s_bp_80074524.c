/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern s32 Heap_Free(void *ptr);

#ifdef NON_MATCHING
void s_bp_80074524(void) {
    Heap_Free(sd_comb_800A4D08);
    Heap_Free(sd_comb_800A4D0C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80074524);
#endif
