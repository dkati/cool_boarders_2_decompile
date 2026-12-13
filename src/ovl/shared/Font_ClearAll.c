
void Font_ClearAll(void) {
    s32 i;

    g_FontCount = 0;
    for (i = 0; i < 8; i++) {
        g_Fonts[i].stepX = 0;
        g_Fonts[i].stepY = 0;
        g_Fonts[i].texX = -1;
        g_Fonts[i].texY = -1;
        g_Fonts[i].clutX = -1;
        g_Fonts[i].clutY = -1;
    }
}
