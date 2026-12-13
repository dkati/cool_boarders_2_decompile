extern s32 Rider_PutOnGround();

#ifdef NON_MATCHING
void Rider_PutAtStart(Rider *o, s32 i, s32 dir) {
    StartPlaces a = g_StartX;
    StartPlaces b = g_StartZ;
    s32 k;
    s32 v;

    if (dir != 0) {
        k = (dir != -1) * 2;
    } else {
        k = 1;
    }
    v = a.v[i][k];
    if (g_Mirrored == -1) {
        v = -v;
    }
    Rider_PutOnGround(o, 1, (s16)v, 0, (s16)b.v[i][k]);
    o->last = o->now;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutAtStart);
#endif
