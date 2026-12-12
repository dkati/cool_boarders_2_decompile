#ifdef NON_MATCHING
/* Do the paths a-b and c-d cross, seen from above? Returns 0 if not, -1
   when d is on the far side (going through), -2 when on the near side;
   `at` gets the crossing point (y = 0). Points are {x, y, z}. */
s32 s_comb_800722F8(s32 *a, s32 *b, s32 *c, s32 *d, s32 *at) {
    s32 ax0 = a[0] < b[0] ? a[0] : b[0], ax1 = a[0] < b[0] ? b[0] : a[0];
    s32 az0 = a[2] < b[2] ? a[2] : b[2], az1 = a[2] < b[2] ? b[2] : a[2];
    s32 cx0 = c[0] < d[0] ? c[0] : d[0], cx1 = c[0] < d[0] ? d[0] : c[0];
    s32 cz0 = c[2] < d[2] ? c[2] : d[2], cz1 = c[2] < d[2] ? d[2] : c[2];
    s32 nx, nz, dx, dz, den, num, side;

    if (cx1 < ax0 || ax1 < cx0 || cz1 < az0 || az1 < cz0) {
        return 0;
    }
    nx = b[2] - a[2];
    nz = a[0] - b[0];
    dx = d[0] - c[0];
    dz = d[2] - c[2];
    den = nx * dx + nz * dz;
    num = nx * (a[0] - c[0]) + nz * (a[2] - c[2]);
    if (den == 0) {
        return 0;
    }
    at[1] = 0;
    at[0] = c[0] + dx * num / den;
    at[2] = c[2] + dz * num / den;
    if (at[0] < ax0 || ax1 < at[0] || at[2] < az0 || az1 < at[2] ||
        at[0] < cx0 || cx1 < at[0] || at[2] < cz0 || cz1 < at[2]) {
        return 0;
    }
    side = nx * (d[0] - a[0]) + nz * (d[2] - a[2]);
    num = -num; /* > 0: c is on the near side */
    if ((num > 0 && side <= 0) || (num >= 0 && side < 0)) {
        return -1;
    }
    return -2;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800722F8);
#endif
