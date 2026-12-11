extern s32 sd_comb_800A4BA4;   /* count */
extern s32 sd_comb_800A4CA4[]; /* the last of 64 entries */

#ifdef NON_MATCHING
void s_comb_80072164(void) {
    s32 i;

    sd_comb_800A4BA4 = 0;
    for (i = 63; i >= 0; i--) {
        (sd_comb_800A4CA4 - 63)[i] = -1;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80072164);
#endif
