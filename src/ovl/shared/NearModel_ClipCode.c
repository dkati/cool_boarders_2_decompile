extern s32 g_ClipLeft; /* left */
extern s32 g_ClipTop; /* top */
extern s32 g_ClipRight; /* right */
extern s32 g_ClipBottom; /* bottom */

/* Clip code of a point: 1 left, 2 right, 4 above, 8 below */
s16 NearModel_ClipCode(s16 x, s16 y) {
    s16 c = x < g_ClipLeft;

    if (g_ClipRight < x) {
        c |= 2;
    }
    if (y < g_ClipTop) {
        c |= 4;
    }
    if (g_ClipBottom < y) {
        c |= 8;
    }
    return c;
}
