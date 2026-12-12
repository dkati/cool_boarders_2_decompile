extern s32 sd_comb_800A5AE8;

#ifdef NON_MATCHING
/* Height of the plane through corner c with normal nx, ny, nz at (x, z) */
static s32 s_comb_8007007C_h(s16 *c, s32 nx, s32 ny, s32 nz, s32 x, s32 z) {
    return (nx * (c[0] - x) + ny * c[1] + nz * (c[2] - z)) / ny;
}

/* The slope of the ground under the record q, as two angles: along x in
   the high half, along z in the low half */
s32 s_comb_8007007C(u8 *q) {
    s32 *tri = (s32 *)(sd_comb_800A5AE8 + *(s16 *)(q + 0x14) * 0x38);
    s16 *c = (s16 *)(q + 0x1C);
    s32 nx = *(s32 *)(q + 0x3C);
    s32 ny = *(s32 *)(q + 0x40);
    s32 nz = *(s32 *)(q + 0x44);
    s16 x = *(s32 *)(q + 4) - tri[0];
    s16 z = *(s32 *)(q + 0xC) - tri[2];
    s32 h, ax, az;

    if (ny == 0) {
        ny = 1;
    }
    h = s_comb_8007007C_h(c, nx, ny, nz, x, z);
    ax = ratan2(s_comb_8007007C_h(c, nx, ny, nz, (s16)(x + 0x40), z) - h, 0x40);
    az = ratan2(s_comb_8007007C_h(c, nx, ny, nz, x, (s16)(z + 0x40)) - h, 0x40);
    return (((ax << 20) >> 20) << 16) | (((az << 20) >> 20) & 0xFFFF);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007007C);
#endif
