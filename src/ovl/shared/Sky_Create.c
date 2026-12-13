extern u8 g_SkyColour[3];   /* its colour */

#ifdef NON_MATCHING
/* Make the sky dome: 3 rings of 16 points from elevation el + 0x280 (in
   growing steps), then 7 rings from el + 0xE80 (0x80 apart), starting at
   angle a. */
void Sky_Create(u8 r, u8 g, u8 b, s32 a, s32 el) {
    s32 step;
    s32 e;
    s32 e2;
    s32 lat;
    s32 ang;
    s32 i;
    s32 j;
    SVECTOR *v;

    g_SkyPoints = Heap_Alloc(0x500);
    g_SkyColour[0] = r;
    g_SkyColour[1] = g;
    g_SkyColour[2] = b;
    step = el + 0x280;
    e = step;
    e2 = el + 0xE80;
    for (i = 0; i < 3; i++) {
        lat = e / 4 + 0xC00;
        for (j = 0, ang = a; j < 16; j++, ang += 0x100) {
            v = &g_SkyPoints[i * 16 + j];
            v->vx = (s16)rsin(ang) * rcos(lat) >> 12;
            v->vy = rsin(lat);
            v->vz = rcos(ang) * rcos(lat) >> 12;
        }
        e += step;
    }
    for (i = 0; i < 7; i++) {
        for (j = 0, ang = a; j < 16; j++, ang += 0x100) {
            v = &g_SkyPoints[48 + i * 16 + j];
            v->vx = (s16)rsin(ang) * rcos(e2) >> 12;
            v->vy = rsin(e2);
            v->vz = rcos(ang) * rcos(e2) >> 12;
        }
        e2 += 0x80;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Sky_Create);
#endif
