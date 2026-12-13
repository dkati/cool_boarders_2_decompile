typedef struct { s16 dqa; s32 dqb; u8 r, g, b, pad; } Fog; /* GsFOGPARAM */
extern SceneLight g_Lights[3];
extern s32 g_CourseFog;
extern u8 g_CourseLights[16][12]; /* 3 x {r, g, b of a light, ambient} */
extern void GsSetLightMode();
extern void GsSetFogParam();

#ifdef NON_MATCHING
/* Set the three course lights, the ambient light and (course light set 6,
   the only one) the black fog */
void Lights_Set(s32 set) {
    SceneLight *l = g_Lights;
    u8 *c = g_CourseLights[set];
    Fog fog;
    s32 i;

    l[0].x = 0;
    l[0].y = 1;
    l[0].z = -1;
    l[1].x = -2;
    l[1].y = 1;
    l[1].z = 1;
    l[2].x = 1;
    l[2].y = 1;
    l[2].z = 1;
    for (i = 0; i < 3; i++) {
        l[i].r = c[i * 4];
        l[i].g = c[i * 4 + 1];
        l[i].b = c[i * 4 + 2];
        GsSetFlatLight(i, &l[i]);
    }
    GsSetAmbient(c[3] | 0x400, c[7] | 0x400, c[11] | 0x400);
    if (set == 6) {
        g_CourseFog = 1;
        GsSetLightMode(1);
        fog.dqa = -0x1C00;
        fog.dqb = 0x147AE14;
        fog.r = fog.g = fog.b = 0;
        GsSetFogParam(&fog);
    } else {
        g_CourseFog = 0;
        GsSetLightMode(0);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Lights_Set);
#endif
