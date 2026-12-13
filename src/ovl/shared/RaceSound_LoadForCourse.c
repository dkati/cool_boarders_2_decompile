typedef struct {
    s16 v[4];
} S8006684C_A;
typedef struct {
    s16 v[16];
} S8006684C_B;
extern S8006684C_A g_RiderVoices2;
extern S8006684C_B g_CourseEffects3;
extern void RaceSound_LoadFiles();
extern void SoundQueue_Clear();

/* Load the effects of the course and the voice of the rider */
void RaceSound_LoadForCourse(void) {
    S8006684C_A a = g_RiderVoices2;
    S8006684C_B b = g_CourseEffects3;

    RaceSound_LoadFiles(b.v[g_Race->course], a.v[g_Race->rider]);
    SoundQueue_Clear();
}
