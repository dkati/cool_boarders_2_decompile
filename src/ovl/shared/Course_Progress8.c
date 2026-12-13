#ifdef NON_MATCHING
/* Course_Progress of course 8: the pieces of its second way */
s32 Course_Progress8(s32 y, s32 d) {
    s32 x = y;

    if (x > 82) {
        if (x < 129) {
            y = (x - 82) * 59 / 46 + 82;
        } else {
            y = x - 46;
        }
    }
    return ((y << 8) - y) / d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_Progress8);
#endif
