extern u16 sd_comb_8009C588[5][6];

#ifdef NON_MATCHING
/* VRAM animation settings for scene n (0-4) */
void s_comb_8007E960(u32 n) {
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
    a = sd_comb_8009C588[n][0];
    b = sd_comb_8009C588[n][1];
    c = sd_comb_8009C588[n][2];
    d = sd_comb_8009C588[n][3];
    e = sd_comb_8009C588[n][4];
    f = sd_comb_8009C588[n][5];
    g_Buttons[15] = 0x800;
    g_Buttons[7] = a;
    g_Buttons[5] = b;
    g_Buttons[4] = c;
    g_Buttons[6] = d;
    g_Buttons[11] = e;
    g_Buttons[12] = f;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E960);
#endif
