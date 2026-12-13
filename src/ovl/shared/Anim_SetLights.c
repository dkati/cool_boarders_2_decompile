extern S80097074 g_AnimLight1;
extern S80097074 g_AnimLight2;
extern S80097074 g_AnimLight3;

/* Set any of the three lights that animations change (NULL = leave as it is) */
void Anim_SetLights(S80097074 *a, S80097074 *b, S80097074 *c) {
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
