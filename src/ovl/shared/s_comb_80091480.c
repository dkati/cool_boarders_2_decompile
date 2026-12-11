#ifdef NON_MATCHING
/* Unpack rows: each row has a bit mask (bit set = a new byte follows,
   clear = repeat the byte above). The first row must be all new.
   Returns 0 if it is not, else -1. */
s32 s_comb_80091480(u8 *src, u8 *dst) {
    u8 prev[0x100];
    u8 *p = src + 8;
    u8 *mask = p;
    s32 i;
    u8 w = src[3];
    u32 size = *(u32 *)(src + 4);
    s32 stride = (w >> 3) + ((w & 7) != 0);
    u8 c;

    for (i = 0; i < w; i++) {
        if (!((mask[i / 8] >> (i - (i / 8) * 8)) & 1)) {
            break;
        }
    }
    if (i < w) {
        return 0;
    }
    while ((u32)(p - src) < size) {
        mask = p;
        p += stride;
        for (i = 0; i < w; i++) {
            if ((mask[i / 8] >> (i - (i / 8) * 8)) & 1) {
                c = *p++;
                prev[i] = c;
            } else {
                c = prev[i];
            }
            dst[i] = c;
        }
        dst += w;
    }
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80091480);
#endif
