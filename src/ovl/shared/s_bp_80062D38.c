/* for: bp comb hp omt sbc1 sbc2 */
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
extern s32 func_8001F378(void *ptr);

#ifdef NON_MATCHING
/* Free the moving course parts (s_hp_80062EB0) */
void s_bp_80062D38(void) {
    func_8001F378(sd_comb_800A5B04);
    func_8001F378(sd_comb_800A5D18);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80062D38);
#endif
