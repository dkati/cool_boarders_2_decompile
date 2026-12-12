#ifdef NON_MATCHING
/* Slide p along the rail a -> b for one frame at `speed`; out (may be p)
   gets the new x and z, not beyond the rail's ends. Returns the rail's
   direction. */
s32 s_comb_800709BC(s32 *a, s32 *b, s32 *p, s32 *out, s32 speed) {
    s32 len, ang;
    s32 d = s_comb_80070760_along(a, b, p, &len, &ang);
    s32 step = (speed >> 4) / 30;

    d += step;
    if (d <= 0) {
        out[0] = a[0];
        out[2] = a[2];
    } else if (d < len) {
        out[0] = p[0] + (step * rsin(ang) >> 12);
        out[2] = p[2] + (step * rcos(ang) >> 12);
    } else {
        out[0] = b[0];
        out[2] = b[2];
    }
    return ang;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800709BC);
#endif
