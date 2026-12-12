typedef struct { s32 x, y, z; u8 r, g, b, pad; } S80063E24_L; /* GsF_LIGHT */
typedef struct { s16 dqa; s32 dqb; u8 r, g, b, pad; } S80063E24_F; /* GsFOGPARAM */
extern S80063E24_L sd_comb_800A5CD8[3];
extern s32 sd_comb_800A5F00;
extern u8 sd_comb_8009829C[16][12]; /* 3 x {r, g, b of a light, ambient} */
extern void GsSetLightMode();
extern void GsSetFogParam();

#ifdef NON_MATCHING
/* Set the three course lights, the ambient light and (course light set 6,
   the only one) the black fog */
void s_comb_80063E24(s32 set) {
    S80063E24_L *l = sd_comb_800A5CD8;
    u8 *c = sd_comb_8009829C[set];
    S80063E24_F fog;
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
        sd_comb_800A5F00 = 1;
        GsSetLightMode(1);
        fog.dqa = -0x1C00;
        fog.dqb = 0x147AE14;
        fog.r = fog.g = fog.b = 0;
        GsSetFogParam(&fog);
    } else {
        sd_comb_800A5F00 = 0;
        GsSetLightMode(0);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80063E24);
#endif
