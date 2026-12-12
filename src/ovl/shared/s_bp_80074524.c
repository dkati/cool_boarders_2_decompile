/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern s32 func_8001F378(void *ptr);

#ifdef NON_MATCHING
void s_bp_80074524(void) {
    func_8001F378(sd_comb_800A4D08);
    func_8001F378(sd_comb_800A4D0C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80074524);
#endif
