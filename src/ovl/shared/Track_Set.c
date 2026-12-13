extern s32 g_ComputerLastX[8];
extern s32 g_ComputerLastZ[8];

void Track_Set(s32 arg0) {
    s16 i;

    for (i = 0; i < 8; i++) {
        g_ComputerLastX[i] = 0;
        g_ComputerLastZ[i] = 0;
    }
    g_Track = (ShTrack *)arg0;
}
