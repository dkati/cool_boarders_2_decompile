#ifdef NON_MATCHING
/* Turn the table's offsets (in words, after the header) into pointers, once.
   Returns the number of entries. */
u8 s_comb_80091424(u8 *h) {
    u8 state = h[2];
    u8 n = h[3];
    s32 *p;
    s32 i;

    if (state != 0 && state < 0xFF) {
        p = (s32 *)(h + 4);
        for (i = 1; i <= n; i++) {
            *p = (s32)(h + *p * 4);
            p++;
        }
        h[2] = 0;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80091424);
#endif
