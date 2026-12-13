#ifdef NON_MATCHING
#if defined(OVL_BP) || defined(OVL_FREE)
extern s16 sd_bp_8009610C[7];
extern s16 sd_bp_8009611C[7];
extern s16 sd_bp_8009612C[16];
#else
extern s16 sd_comb_80098908[7];  /* voices, by course */
extern s16 sd_comb_80098918[16]; /* effects */
#endif
extern void s_comb_800658FC();
extern void func_80016804();

/* Load the sounds of the race */
void s_comb_800657DC(void) {
    ShRace *race = sd_comb_800A5D5C;

#if defined(OVL_BP) || defined(OVL_FREE)
    s16 *voices = rand() & 1 ? sd_bp_8009610C : sd_bp_8009611C; /* one of two speakers */

    s_comb_800658FC(sd_bp_8009612C[race->unk14], voices[race->unk0]);
#elif defined(OVL_OMT)
    s_comb_800658FC(0x3D, sd_comb_80098908[race->unk0]);
#else
    s_comb_800658FC(sd_comb_80098918[race->unk14], sd_comb_80098908[race->unk0]);
#endif
    func_80016804();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800657DC);
#endif
