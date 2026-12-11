extern void s_comb_80078560();

/* Animated icon: 8 frames of 6 ticks each */
void s_comb_8006C2C8(s32 arg0, s32 *tick, s32 paused, s32 arg3) {
    s32 t = *tick;

    if (paused == 0) {
        t++;
    }
    t %= 48;
    s_comb_80078560(arg0, -152, 88, arg3, t / 6);
    *tick = t;
}
