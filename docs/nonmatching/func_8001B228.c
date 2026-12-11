/* func_8001B228 - controller init. NEAR MATCH (same size).
 * Only the constant/store schedule differs: the original loads 0x80 into v1 and
 * 0x18 into v0 up front, stores the 0x18 pair, then the 0x80 chain
 * (FC4, FC2, FCC, FCA, FD2), then 0x60. Tried all orders of the three chains
 * (27-30 diff lines each). */
/* Controller init: clear the send buffers, set default analog calibration
   (centre 0x80, dead zone 0x18, range 0x60; negCon twist and buttons), start pads */
void func_8001B228(void) {
    s32 i;

    for (i = 0; i < 0x22; i++) {
        ((u8 *)&D_80058F00[0])[i] = 0;
        ((u8 *)&D_80058F00[1])[i] = 0;
    }
    D_80057FC2[0].dead = D_80057FC2[1].dead = 0x18;
    D_80057FD2 = D_80057FC2[1].center[0] = D_80057FC2[1].center[1] = D_80057FC2[0].center[0] = D_80057FC2[0].center[1] = 0x80;
    D_80057FC2[0].range = D_80057FC2[1].range = 0x60;
    D_80057FD6 = 0x64;
    D_80057FD8.min = D_80057FD4 = 8;
    D_80057FD8.range = 0xC8;
    InitPAD((char *)&D_80058B58[0], 0x22, (char *)&D_80058B58[1], 0x22);
    SendPAD((char *)&D_80058F00[0], 0x22, (char *)&D_80058F00[1], 0x22);
    StartPAD();
}
