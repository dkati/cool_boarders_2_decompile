/* for: bp comb free hp omt sbc1 vs */
#ifdef NON_MATCHING
#if defined(OVL_BP) || defined(OVL_FREE)
extern s16 g_SpeakerAVoices[7];
extern s16 g_SpeakerBVoices[7];
extern s16 g_CourseEffects2[16];
#else
extern s16 g_RiderVoices[7];  /* by rider */
extern s16 g_CourseEffects[16]; /* by course */
#endif
extern void RaceSound_LoadFiles();
extern void SoundQueue_Clear();

/* Load the sounds of the race */
void RaceSound_Load(void) {
    ShRace *race = g_Race;

#if defined(OVL_BP) || defined(OVL_FREE)
    s16 *voices = rand() & 1 ? g_SpeakerAVoices : g_SpeakerBVoices; /* one of two speakers */

    RaceSound_LoadFiles(g_CourseEffects2[race->course], voices[race->rider]);
#elif defined(OVL_OMT)
    RaceSound_LoadFiles(0x3D, g_RiderVoices[race->rider]);
#else
    RaceSound_LoadFiles(g_CourseEffects[race->course], g_RiderVoices[race->rider]);
#endif
    SoundQueue_Clear();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceSound_Load);
#endif
