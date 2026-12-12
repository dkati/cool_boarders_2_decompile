typedef struct S80069814 {
    s32 w[4];
} S80069814; /* GsF_LIGHT */

/* Three flat lights and an ambient level of 1/n */
void s_main_sel_80069814(S80069814 *lights, s16 n) {
    s16 i;
    s32 a;

    for (i = 0; i < 3; i++) {
        GsSetFlatLight(i, &lights[i]);
    }
    a = 0x1000 / n;
    GsSetAmbient(a, a, a);
}
