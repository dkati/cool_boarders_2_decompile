#ifdef NON_MATCHING
/* Course_Progress of course 9: the pieces of its second way */
s32 Course_Progress9(s32 t, s32 div) {
    if (t >= 4) {
        if (t < 0x18) {
            t = (t - 3) * 21 / 20 + 3;
        } else if (t < 0x2D) {
            t = t - 0x14;
        } else if (t < 0x3A) {
            t = t - 0x14;
        } else if (t < 0x40) {
            t = t - 0x14;
        } else if (t < 0x63) {
            t = t - 0x14;
        } else if (t < 0x69) {
            t = t - 0x3D;
        } else if (t < 0x83) {
            t = (t - 0x68) * 31 / 26 + 0x2B;
        } else if (t < 0x86) {
            t = (t - 0x82) * 4 / 3 + 0x4A;
        } else if (t < 0x89) {
            t = t * 2 - 0xDF;
        } else if (t < 0x8E) {
            t = (t - 0x88) * 6 / 5 + 0x2B;
        } else if (t < 0xA5) {
            t = (t - 0x8D) * 25 / 21 + 0x31;
        } else {
            t = t - 0x56;
        }
    }
    return (t * 256 - t) / div;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_Progress9);
#endif
