/* for: bp comb hp omt sbc1 sbc2 */
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
extern s32 Heap_Free(void *ptr);

#ifdef NON_MATCHING
/* Free the moving course parts (s_hp_80062EB0) */
void s_bp_80062D38(void) {
    Heap_Free(sd_comb_800A5B04);
    Heap_Free(sd_comb_800A5D18);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80062D38);
#endif
