#ifdef NON_MATCHING
/* Length of (x, y) */
s32 Vector_Length(s16 x, s16 y) {
    s32 ax = x;
    s32 ay = y;

    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    return SquareRoot0(ax * ax + ay * ay);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Vector_Length);
#endif
