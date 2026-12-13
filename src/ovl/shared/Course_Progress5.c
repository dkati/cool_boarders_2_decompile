#ifdef NON_MATCHING
/* Course_Progress of course 5: the pieces of its second way */
s32 Course_Progress5(s32 y, s32 d) {
    s32 x = y;

    if (x > 61) {
        if (x < 72) {
            y = (x - 61) * 12 / 10 + 61;
        } else {
            y = x - 10;
        }
    }
    return ((y << 8) - y) / d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_Progress5);
#endif
