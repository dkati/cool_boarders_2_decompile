extern u8 *sd_comb_800A5B10[2];
extern s32 s_bp_80073420();

#ifdef NON_MATCHING
/* Give the player's rider its name / id (4 letters) and start it again */
void s_comb_8006076C(u8 *id) {
    u8 *r = sd_comb_800A5B10[0];
    s32 i;

    for (i = 0; i < 4; i++) {
        r[0xCBC + i] = id[i];
    }
    s_bp_80073420(r);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006076C);
#endif
