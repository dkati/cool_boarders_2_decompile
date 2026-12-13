extern void Hud_DrawRiderMark();

#ifdef NON_MATCHING
/* Shake: for the first `period` ticks of every 2 * period, by v (at most
   1024) scaled to 150 */
void Hud_BlinkRiderMark(DrawTable *w, s32 *tick, s32 paused, s32 period, s32 v) {
    s32 s;
    s32 m;

    if (*tick >= 0) {
        if (*tick < period) {
            s = -150;
            if (v >= 0) {
                s = 150;
            } else {
                v = -v;
            }
            if (v > 1024) {
                v = 1024;
            }
            m = s * v;
            Hud_DrawRiderMark(w, m / 1024);
        }
        if (paused == 0) {
            if (++*tick >= period * 2) {
                *tick = 0;
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_BlinkRiderMark);
#endif
