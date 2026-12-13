typedef struct {
    u8 u, v;
    s16 w, h;
    u16 clut;
    u16 tpage;
} S8008EBB0_C;
extern u16 g_FrameCount; /* frame counter */
extern S8008EBB0_C g_EndMenuTitle;
extern void Sound_PlayEffect();
extern void Music_Play();
extern void *MenuBackground_Draw();
extern void *EndMenu_DrawItems();
extern void *Draw_TurnedCell();

#ifdef NON_MATCHING
/* The "continue?" panel: a title slides down over the first 15 frames;
   from frame 0xD2 the 3-item menu slides in over the tiled background and
   bounces (as in MatchPanel_SlideIn). *step is -2 once it has settled. */
u32 *EndMenu_Draw(u_long *ot, u32 *p, s32 *step, s32 hold) {
    S8008EBB0_C title = g_EndMenuTitle;
    s32 t = *step;
    s32 dx = 0, dy = 0, k, y;
    s32 done = 0;

    if (t == 0) {
        Music_Play(0x11, 1);
    }
    if (t < 0) {
        return p;
    }
    t -= 0xD2;
    if (t == 0) {
        Sound_PlayEffect(0xF, 0xC8);
    }
    if (t >= 0) {
        if (t < 9) {
            k = 9 - t;
            dx = -(k << 8) / 10;
            dy = -(k * 0xF0) / 10;
        } else {
            t -= 9;
            if (t < 3) {
                k = 1 - t;
                dx = dy = (k * k - 4) * 2;
            } else {
                t -= 3;
                if (t <= 0) {
                    k = -t;
                    dx = dy = (k * k - 1) * 2;
                } else {
                    done = 1;
                    hold = 1;
                }
            }
        }
        if (t >= 0 && *step >= 0) {
            p = MenuBackground_Draw(ot, EndMenu_DrawItems(ot, p, dx, dy, -0xA0, -0x78, -1, g_FrameCount), dx, dy, -0xA0, -0x78);
        }
    }
    if (*step < 15) {
        k = 13 - *step;
        y = -k * k - 0x1C;
    } else {
        y = -0x20;
    }
    p = Draw_TurnedCell((u32 *)ot, (POLY_FT4 *)p, 0, y, (TexCell *)&title, 0x1000, 0);
    if (done) {
        *step = -2;
    }
    if (hold == 0) {
        (*step)++;
        g_FrameCount += 2;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, EndMenu_Draw);
#endif
