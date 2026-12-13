/* Number of bits set in the low 16 bits */
s32 Bits_Count(s32 x) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (((x & 0xFFFF) >> i) & 1) {
            n++;
        }
    }
    return n;
}
