/* func_8001D968 - load the next of 3 rotating race files. NEAR MATCH (75 vs 76).
 * Same problem as func_8001D8B4: the original keeps &D_800570C8 in s0 (set at the
 * very top) and stores through it at offsets 0 and 8, while the other setup
 * globals (CA, CC, CE) are addressed directly. GCC folds the pointer away.
 * Tried: local pointer, `register` pointer. */
/* Load the next of the 3 rotating race files: take its course/mode values into
   the race setup (and derive the course slot), then advance the rotation.
   Returns the rotation index used */
s16 func_8001D968(void) {
    s16 *setup = D_800570C8;
    u8 *hdr;
    s16 a, c;
    s32 idx;

    if (func_8001E968(D_80047D5C[D_80047D68], (void **)&hdr, 0) > 0) {
        D_800570DC = hdr[9];
        a = *(s16 *)(hdr + 0xA);
        setup[0] = a;
        c = *(s16 *)(hdr + 0xC);
        D_800570CC = 0;
        D_800570CE = 0;
        D_800570CA = c;
        if (a < 5) {
            if ((s16)(c % 4) == 3) {
                setup[4] = c / 4 + 0x12;
            } else {
                setup[4] = c / 4 * 6;
            }
        } else {
            setup[4] = a + 0x10;
        }
    }
    idx = D_80047D68;
    D_80047D68 = (idx + 1) % 3;
    return idx;
}
