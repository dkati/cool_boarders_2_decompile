extern u16 g_FrameCount; /* frame counter */
extern void Sound_PlayEffect();
extern void *MenuBackground_Draw();
extern void *MatchPanel_Draw();

#ifdef NON_MATCHING
/* Slide-in animation of a panel over the tiled background: *step counts
   the frames (0-8 slide in, 9-12 bounce); after that it is -2 (done) */
u32 *MatchPanel_SlideIn(u_long *ot, u32 *p, s32 *rule, s32 *step, s32 hold, s32 a5) {
    s32 t = *step;
    s32 dx = 0, dy = 0, k;

    if (t == 0) {
        Sound_PlayEffect(0xF, 0xC8);
    }
    if (t < 0) {
        return p;
    }
    if (t < 9) {
        k = 9 - t;
        dx = -(k << 8) / 10;
        dy = -(k * 0xF0) / 10;
    } else if (t - 9 < 3) {
        k = 1 - (t - 9);
        dx = dy = (k * k - 4) * 2;
    } else if (t - 12 <= 0) {
        k = -(t - 12);
        dx = dy = (k * k - 1) * 2;
    } else {
        *step = -2;
        hold = 1;
    }
    if (*step >= 0) {
        p = MenuBackground_Draw(ot, MatchPanel_Draw(ot, p, dx, dy, -0xA0, -0x78, 0, -1, rule, a5, g_FrameCount),
                          dx, dy, -0xA0, -0x78);
    }
    if (hold == 0) {
        (*step)++;
        g_FrameCount += 2;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MatchPanel_SlideIn);
#endif
