extern u8 g_MdecPackedVlcTable[];

#ifdef NON_MATCHING
/* Unpack the default data (bytes < 0xF0: copy n+1 bytes, from the input
   or from `back` bytes before; 0xF0: plain copy; 0xF1xx-0xFFxx: set back;
   0xFFFF ends), then undo the delta coding of the 16-bit words */
void DecDCTvlcBuild(u8 *dst) {
    u8 *s = g_MdecPackedVlcTable;
    u8 *d = dst;
    s32 back = 0;
    u32 c;
    s32 i;

    do {
        c = *s++;
        if (c < 0xF0) {
            if (back != 0) {
                for (; (s32)c >= 0; c--) {
                    *d = *(d - back);
                    d++;
                }
            } else {
                for (; (s32)c >= 0; c--) {
                    *d++ = *s++;
                }
            }
        } else if (c == 0xF0) {
            back = 0;
        } else {
            back = ((c << 8) | *s++) - 0xF0FF;
        }
    } while (back != 0xF00);
    for (i = 4; i < 0x8800; i++) {
        ((u16 *)dst)[i] ^= ((u16 *)dst)[i - 4];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, DecDCTvlcBuild);
#endif
