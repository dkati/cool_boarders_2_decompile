#ifdef NON_MATCHING
/* n as decimal into buf, width digits (0: as many as needed), padded on the
   left with pad; with pad 0 the padding is dropped. Returns 0 if n < 0. */
s32 s_comb_80095AEC(s32 n, u8 *buf, s32 width, s8 pad) {
    s32 r;
    s32 i;
    s32 j;
    u8 *p;
    u8 t;

    if (n < 0) {
        r = 0;
        n = -n;
    } else {
        r = -1;
    }
    i = 0;
    while (n > 0 && (width <= 0 || i < width)) {
        i++;
        *buf++ = n % 10 + '0';
        n /= 10;
    }
    buf -= i;
    if (width <= 0) {
        width = i;
    }
    if (i == 0) {
        buf[0] = '0';
        i = 1;
    }
    for (p = buf + i; p < buf + width; p++) {
        *p = pad;
    }
    for (i = 0; i < width / 2; i++) {
        t = buf[i];
        buf[i] = buf[width - i - 1];
        buf[width - i - 1] = t;
    }
    buf[width] = 0;
    if ((u8)pad == 0) {
        i = 0;
        while (buf[i] == 0) {
            i++;
        }
        j = 0;
        while (buf[i] != 0) {
            buf[j++] = buf[i++];
        }
        buf[j] = buf[i];
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80095AEC);
#endif
