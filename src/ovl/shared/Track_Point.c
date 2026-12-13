extern s16 Track_Direction();

#ifdef NON_MATCHING
/* Point i of track sections j and k (mirrored when flip) */
s16 Track_Point(s16 i, s16 j, s16 k, VECTOR *out, s16 flip) {
    s32 x0, z0, x1, z1;
    ShTrack *a;
    ShTrack *b;

    if (flip) {
        out->vx = -g_Track[j].x[i];
    } else {
        out->vx = g_Track[j].x[i];
    }
    a = &g_Track[j];
    out->vz = a->z[i];
    if (flip) {
        b = &g_Track[k];
        z1 = b->z[i];
        x0 = -a->x[i];
        x1 = -b->x[i];
    } else {
        b = &g_Track[k];
        x0 = a->x[i];
        x1 = b->x[i];
        z1 = b->z[i];
    }
    return Track_Direction(x0, a->z[i], x1, z1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Track_Point);
#endif
