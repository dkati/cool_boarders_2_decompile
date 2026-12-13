#ifdef NON_MATCHING
extern void Sound_SetPaused();
extern void Music_Pause();

/* Pause: the music and the voices of the race stop */
void RaceSound_Pause(void) {
    Sound_SetPaused();
    Music_Pause();
    SpuSetKey(0, 0x780FF);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceSound_Pause);
#endif
