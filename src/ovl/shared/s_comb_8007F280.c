/* Angle (4096 = full turn; 0xF800 straight up, -1 for no direction) of the direction from (x0, y0) to (x1, y1) */
s16 s_comb_8007F280(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 dx = x1 - x0;
    s32 dy = y0 - y1;
    s32 a;

    if (dx == 0) {
        if (dy == 0) {
            a = -1;
        } else {
            a = (dy >= 0) ? 0xF800 : 0;
        }
    } else {
        a = -ratan2(dx, dy);
    }
    return a;
}
