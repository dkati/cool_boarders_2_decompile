extern LightWords g_AnimLight1;
extern LightWords g_AnimLight2;
extern LightWords g_AnimLight3;

/* Set any of the three lights that animations change (NULL = leave as it is) */
void Anim_SetLights(LightWords *a, LightWords *b, LightWords *c) {
    if (a != NULL) {
        g_AnimLight1 = *a;
    }
    if (b != NULL) {
        g_AnimLight2 = *b;
    }
    if (c != NULL) {
        g_AnimLight3 = *c;
    }
}
