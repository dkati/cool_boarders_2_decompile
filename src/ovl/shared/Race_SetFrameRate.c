extern s32 g_RefreshesPerFrame;

void Race_SetFrameRate(s32 arg0) {
    if (arg0 >= 0 && arg0 != 1) {
        g_RefreshesPerFrame = arg0;
    }
}
