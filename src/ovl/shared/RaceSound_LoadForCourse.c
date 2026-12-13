typedef struct {
    s16 v[4];
} RiderVoiceList;
typedef struct {
    s16 v[16];
} CourseEffectList;
extern RiderVoiceList g_RiderVoices2;
extern CourseEffectList g_CourseEffects3;
extern void RaceSound_LoadFiles();
extern void SoundQueue_Clear();

/* Load the effects of the course and the voice of the rider */
void RaceSound_LoadForCourse(void) {
    RiderVoiceList a = g_RiderVoices2;
    CourseEffectList b = g_CourseEffects3;

    RaceSound_LoadFiles(b.v[g_Race->course], a.v[g_Race->rider]);
    SoundQueue_Clear();
}
