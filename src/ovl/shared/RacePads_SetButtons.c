
/* Pad button bits, in the order the game uses them */
void RacePads_SetButtons(void) {
    g_Buttons[0] = 0x1000;
    g_Buttons[1] = 0x4000;
    g_Buttons[2] = 0x8000;
    g_Buttons[3] = 0x2000;
    g_Buttons[4] = 0x10;
    g_Buttons[5] = 0x40;
    g_Buttons[6] = 0x80;
    g_Buttons[7] = 0x20;
    g_Buttons[8] = 0x200;
    g_Buttons[9] = 0x400;
    g_Buttons[10] = 0x100;
    g_Buttons[11] = 8;
    g_Buttons[12] = 2;
    g_Buttons[13] = 4;
    g_Buttons[14] = 1;
    g_Buttons[15] = 0x800;
}
