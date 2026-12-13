#ifdef NON_MATCHING
#if defined(OVL_BP) || defined(OVL_FREE)
extern s16 sd_bp_8009610C[7];
extern s16 sd_bp_8009611C[7];
extern s16 sd_bp_8009612C[16];
#else
extern s16 sd_comb_80098908[7];  /* voices, by course */
extern s16 sd_comb_80098918[16]; /* effects */
#endif
extern void RaceSound_LoadFiles();
extern void SoundQueue_Clear();

/* Load the sounds of the race */
void RaceSound_Load(void) {
    ShRace *race = sd_comb_800A5D5C;

#if defined(OVL_BP) || defined(OVL_FREE)
    s16 *voices = rand() & 1 ? sd_bp_8009610C : sd_bp_8009611C; /* one of two speakers */

    RaceSound_LoadFiles(sd_bp_8009612C[race->unk14], voices[race->unk0]);
#elif defined(OVL_OMT)
    RaceSound_LoadFiles(0x3D, sd_comb_80098908[race->unk0]);
#else
    RaceSound_LoadFiles(sd_comb_80098918[race->unk14], sd_comb_80098908[race->unk0]);
#endif
    SoundQueue_Clear();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceSound_Load);
#endif
