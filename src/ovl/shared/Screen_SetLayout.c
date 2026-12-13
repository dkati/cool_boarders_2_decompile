extern s32 g_ScreenWidth;
extern s32 g_ScreenHeight;
/* view centre and rectangles; 0x800A4A20 is also used as two buffer pointers
   (Race_StartFrame) */
extern s16 g_ScreenLayout[10];

/* Screen layout: the view centre, then the view rectangles (x, y, w, h).
   1: split left/right, 2: split top/bottom, other: one full view */
void Screen_SetLayout(s32 split) {
    switch (split) {
    case 1:
        g_ScreenLayout[0] = g_ScreenWidth / 4;
        g_ScreenLayout[1] = g_ScreenHeight / 2;
        g_ScreenLayout[2] = g_ScreenWidth * 3 / 4;
        g_ScreenLayout[3] = g_ScreenHeight / 2;
        g_ScreenLayout[2] = 0;
        g_ScreenLayout[3] = 0;
        g_ScreenLayout[4] = g_ScreenWidth / 2;
        g_ScreenLayout[5] = g_ScreenHeight;
        g_ScreenLayout[6] = g_ScreenWidth / 2;
        g_ScreenLayout[7] = 0;
        g_ScreenLayout[8] = g_ScreenWidth / 2;
        g_ScreenLayout[9] = g_ScreenHeight;
        break;
    case 2:
        g_ScreenLayout[0] = g_ScreenWidth / 2;
        g_ScreenLayout[1] = g_ScreenHeight / 4;
        g_ScreenLayout[2] = g_ScreenWidth / 2;
        g_ScreenLayout[3] = g_ScreenHeight * 3 / 4;
        g_ScreenLayout[2] = 0;
        g_ScreenLayout[3] = 0;
        g_ScreenLayout[4] = g_ScreenWidth;
        g_ScreenLayout[5] = g_ScreenHeight / 2;
        g_ScreenLayout[6] = 0;
        g_ScreenLayout[7] = g_ScreenHeight / 2;
        g_ScreenLayout[8] = g_ScreenWidth;
        g_ScreenLayout[9] = g_ScreenHeight / 2;
        break;
    default:
        g_ScreenLayout[2] = 0;
        g_ScreenLayout[3] = 0;
        g_ScreenLayout[0] = g_ScreenWidth / 2;
        g_ScreenLayout[1] = g_ScreenHeight / 2;
        g_ScreenLayout[4] = g_ScreenWidth;
        g_ScreenLayout[5] = g_ScreenHeight;
        break;
    }
}
