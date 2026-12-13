extern void Sound_ClearPaused();
extern void Music_Resume();

void s_omt_8005F918(void) {
    Sound_ClearPaused();
    Music_Resume(0xE, 2);
}
