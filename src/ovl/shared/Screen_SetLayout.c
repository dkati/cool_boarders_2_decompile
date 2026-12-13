extern s32 D_80058E10; /* screen width */
extern s32 D_80058E18; /* screen height */
/* view centre and rectangles; 0x800A4A20 is also used as two buffer pointers
   (Race_StartFrame) */
extern s16 g_ScreenLayout[10];

/* Screen layout: the view centre, then the view rectangles (x, y, w, h).
   1: split left/right, 2: split top/bottom, other: one full view */
void Screen_SetLayout(s32 split) {
    switch (split) {
    case 1:
        g_ScreenLayout[0] = D_80058E10 / 4;
        g_ScreenLayout[1] = D_80058E18 / 2;
        g_ScreenLayout[2] = D_80058E10 * 3 / 4;
        g_ScreenLayout[3] = D_80058E18 / 2;
        g_ScreenLayout[2] = 0;
        g_ScreenLayout[3] = 0;
        g_ScreenLayout[4] = D_80058E10 / 2;
        g_ScreenLayout[5] = D_80058E18;
        g_ScreenLayout[6] = D_80058E10 / 2;
        g_ScreenLayout[7] = 0;
        g_ScreenLayout[8] = D_80058E10 / 2;
        g_ScreenLayout[9] = D_80058E18;
        break;
    case 2:
        g_ScreenLayout[0] = D_80058E10 / 2;
        g_ScreenLayout[1] = D_80058E18 / 4;
        g_ScreenLayout[2] = D_80058E10 / 2;
        g_ScreenLayout[3] = D_80058E18 * 3 / 4;
        g_ScreenLayout[2] = 0;
        g_ScreenLayout[3] = 0;
        g_ScreenLayout[4] = D_80058E10;
        g_ScreenLayout[5] = D_80058E18 / 2;
        g_ScreenLayout[6] = 0;
        g_ScreenLayout[7] = D_80058E18 / 2;
        g_ScreenLayout[8] = D_80058E10;
        g_ScreenLayout[9] = D_80058E18 / 2;
        break;
    default:
        g_ScreenLayout[2] = 0;
        g_ScreenLayout[3] = 0;
        g_ScreenLayout[0] = D_80058E10 / 2;
        g_ScreenLayout[1] = D_80058E18 / 2;
        g_ScreenLayout[4] = D_80058E10;
        g_ScreenLayout[5] = D_80058E18;
        break;
    }
}
