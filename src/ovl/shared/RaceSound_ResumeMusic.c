extern void Sound_ClearPaused();
extern void Music_Resume();

void RaceSound_ResumeMusic(void) {
    Sound_ClearPaused();
    Music_Resume(0xE, 2);
}
