extern s16 s_comb_8007F280();

#ifdef NON_MATCHING
/* Point i of track sections j and k (mirrored when flip) */
s16 s_comb_8007F134(s16 i, s16 j, s16 k, VECTOR *out, s16 flip) {
    s32 x0, z0, x1, z1;
    ShTrack *a;
    ShTrack *b;

    if (flip) {
        out->vx = -sd_comb_800A4D80[j].x[i];
    } else {
        out->vx = sd_comb_800A4D80[j].x[i];
    }
    a = &sd_comb_800A4D80[j];
    out->vz = a->z[i];
    if (flip) {
        b = &sd_comb_800A4D80[k];
        z1 = b->z[i];
        x0 = -a->x[i];
        x1 = -b->x[i];
    } else {
        b = &sd_comb_800A4D80[k];
        x0 = a->x[i];
        x1 = b->x[i];
        z1 = b->z[i];
    }
    return s_comb_8007F280(x0, a->z[i], x1, z1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007F134);
#endif
