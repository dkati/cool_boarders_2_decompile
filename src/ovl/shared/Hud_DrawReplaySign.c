extern s32 g_ReplaySignOn; /* 0 or -1, flips every 10 calls */
extern s32 g_ReplaySignWait; /* calls left until the next flip */
extern void Hud_DrawReplayPicture();

void Hud_DrawReplaySign(DrawTable *w, s32 paused) {
    if (g_ReplaySignOn != 0) {
        Hud_DrawReplayPicture(w);
    }
    if (paused == 0) {
        if (--g_ReplaySignWait == 0) {
            g_ReplaySignWait = 10;
            g_ReplaySignOn = -(g_ReplaySignOn == 0);
        }
    }
}
