extern u16 g_ButtonLayouts[5][6];

#ifdef NON_MATCHING
/* The buttons of layout n (0-4) of the options */
void RacePads_SetLayout(u32 n) {
    u16 a, b, c, d, e, f;

    if (n >= 5) {
        n = 0;
    }
    g_Buttons[0] = 0x1000;
    g_Buttons[1] = 0x4000;
    g_Buttons[2] = 0x8000;
    g_Buttons[3] = 0x2000;
    g_Buttons[8] = 0x200;
    g_Buttons[9] = 0x400;
    g_Buttons[10] = 0x100;
    g_Buttons[13] = 4;
    g_Buttons[14] = 1;
    a = g_ButtonLayouts[n][0];
    b = g_ButtonLayouts[n][1];
    c = g_ButtonLayouts[n][2];
    d = g_ButtonLayouts[n][3];
    e = g_ButtonLayouts[n][4];
    f = g_ButtonLayouts[n][5];
    g_Buttons[15] = 0x800;
    g_Buttons[7] = a;
    g_Buttons[5] = b;
    g_Buttons[4] = c;
    g_Buttons[6] = d;
    g_Buttons[11] = e;
    g_Buttons[12] = f;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RacePads_SetLayout);
#endif
