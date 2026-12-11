extern s32 sd_comb_800A5B20; /* left */
extern s32 sd_comb_800A5B24; /* top */
extern s32 sd_comb_800A5B28; /* right */
extern s32 sd_comb_800A5B2C; /* bottom */

/* Clip code of a point: 1 left, 2 right, 4 above, 8 below */
s16 s_comb_80092084(s16 x, s16 y) {
    s16 c = x < sd_comb_800A5B20;

    if (sd_comb_800A5B28 < x) {
        c |= 2;
    }
    if (y < sd_comb_800A5B24) {
        c |= 4;
    }
    if (sd_comb_800A5B2C < y) {
        c |= 8;
    }
    return c;
}
