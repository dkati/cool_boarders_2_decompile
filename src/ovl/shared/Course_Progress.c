typedef struct {
    s32 len;
    s32 div;
} ProgressLength;
extern ProgressLength g_ProgressLengths[10];
extern s32 Course_Progress5();
extern s32 Course_Progress6();
extern s32 Course_Progress8();
extern s32 Course_Progress9();

#ifdef NON_MATCHING
/* How far piece t of course k is on the way to the finish, 0 to 255. Courses
   with two ways have a function each, so that both ways count the same. */
s32 Course_Progress(s32 k, s32 t) {
    s32 r;

    if (t < 0) {
        r = 0;
    } else {
        r = 0xFF;
        if (t <= g_ProgressLengths[k].len) {
            switch (k) {
            case 5:
                r = Course_Progress5(t, g_ProgressLengths[5].div);
                break;
            case 6:
                r = Course_Progress6(t, g_ProgressLengths[6].div);
                break;
            case 8:
                r = Course_Progress8(t, g_ProgressLengths[8].div);
                break;
            case 9:
                r = Course_Progress9(t, g_ProgressLengths[9].div);
                break;
            default:
                r = (t * 256 - t) / g_ProgressLengths[k].div;
                break;
            }
        }
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_Progress);
#endif
