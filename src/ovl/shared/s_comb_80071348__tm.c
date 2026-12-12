extern s32 sd_comb_800A4B90;

#ifdef NON_MATCHING
/* One step less to wait (TM has the rest of this function in s_bp_8006FB10) */
void s_comb_80071348(void) {
    if (sd_comb_800A4B90 != 0) {
        sd_comb_800A4B90--;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80071348);
#endif
