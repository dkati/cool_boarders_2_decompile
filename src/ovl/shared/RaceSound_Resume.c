#ifdef NON_MATCHING
extern void Sound_ClearPaused();
extern void Music_Resume();

/* Go on after a pause */
void RaceSound_Resume(void) {
    Sound_ClearPaused();
    if (sd_comb_800A5D5C->pad16 >= 0) {
        Music_Resume();
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceSound_Resume);
#endif
