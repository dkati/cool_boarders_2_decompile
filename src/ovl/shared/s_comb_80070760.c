#ifdef NON_MATCHING
/* How far p is along the line a -> b, seen from above. *len gets the
   length of a -> b, *ang its direction. */
static s32 s_comb_80070760_along(s32 *a, s32 *b, s32 *p, s32 *len, s32 *ang) {
    s32 bx = b[0] - a[0], bz = b[2] - a[2];
    s32 px = p[0] - a[0], pz = p[2] - a[2];
    s32 turn;

    *ang = ratan2(bx, bz);
    turn = ratan2(px, pz) - *ang;
    *len = SquareRoot0((s16)bx * (s16)bx + (s16)bz * (s16)bz);
    return SquareRoot0((s16)px * (s16)px + (s16)pz * (s16)pz) * (rcos(turn) >> 6) >> 6;
}

/* If p is beside the line a -> b (not before or past it): returns 3, and
   out (may be NULL) gets the x and z of the nearest point on it; else 0 */
s32 s_comb_80070760(s32 *a, s32 *b, s32 *p, s32 *out) {
    s32 len, ang;
    s32 d = s_comb_80070760_along(a, b, p, &len, &ang);

    if (d <= 0 || d >= len) {
        return 0;
    }
    if (out != NULL) {
        out[0] = a[0] + (d * rsin(ang) >> 12);
        out[2] = a[2] + (d * rcos(ang) >> 12);
    }
    return 3;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80070760);
#endif
