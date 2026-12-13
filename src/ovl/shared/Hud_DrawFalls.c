extern void Hud_DrawFallCount();

/* The number of falls with a turning picture: 8 pictures, 6 frames each */
void Hud_DrawFalls(s32 arg0, s32 *tick, s32 paused, s32 arg3) {
    s32 t = *tick;

    if (paused == 0) {
        t++;
    }
    t %= 48;
    Hud_DrawFallCount(arg0, -152, 88, arg3, t / 6);
    *tick = t;
}
