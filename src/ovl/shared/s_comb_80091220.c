#ifdef NON_MATCHING
/* Pack a replay: `len` bytes of records of `n` bytes each. Each record is
   written as a bit mask plus only the bytes that changed since the last
   one. Header: "Kid", n, then the packed size as a word. Stops when the
   output is `max` bytes long. */
void s_comb_80091220(u8 *src, u8 *dst, u32 len, s32 max, s32 n) {
    u8 last[256];
    u8 *end = dst + max;
    u8 *out = dst + 8;
    u8 *rec, *mask;
    s32 nmask, i;

    n &= 0xFF;
    nmask = (n + 7) >> 3;
    dst[0] = 'K';
    dst[1] = 'i';
    dst[2] = 'd';
    dst[3] = n;
    mask = out;
    for (i = 0; i < nmask; i++) {
        mask[i] = 0;
    }
    out += nmask;
    for (i = 0; i < n; i++) { /* the first record is written whole */
        last[i] = src[i];
        out[i] = last[i];
        mask[i >> 3] |= 1 << (i & 7);
    }
    out += n;
    for (rec = src + n; (u32)(rec - src) < len && out < end; rec += n) {
        mask = out;
        for (i = 0; i < nmask; i++) {
            mask[i] = 0;
        }
        out += nmask;
        for (i = 0; i < n && out < end; i++) {
            if ((u32)(rec - src + i) < len && rec[i] != last[i]) {
                last[i] = rec[i];
                *out++ = rec[i];
                mask[i >> 3] |= 1 << (i & 7);
            }
        }
    }
    *(s32 *)(dst + 4) = out - dst;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80091220);
#endif
