extern u32 sd_comb_8009A398;

/* mode 0: set the counter, mode 1: add to it (stops at the largest value).
   Returns the counter. */
u32 s_comb_8005B968(u32 n, s32 mode) {
    switch (mode) {
    case 0:
        sd_comb_8009A398 = n;
        break;
    case 1:
        if (sd_comb_8009A398 < ~n) {
            sd_comb_8009A398 += n;
        }
        break;
    }
    return sd_comb_8009A398;
}
