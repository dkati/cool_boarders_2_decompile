typedef struct MenuLight {
    s32 w[4];
} MenuLight; /* GsF_LIGHT */

/* Three flat lights and an ambient level of 1/n */
void Menu_SetLights(MenuLight *lights, s16 n) {
    s16 i;
    s32 a;

    for (i = 0; i < 3; i++) {
        GsSetFlatLight(i, &lights[i]);
    }
    a = 0x1000 / n;
    GsSetAmbient(a, a, a);
}
