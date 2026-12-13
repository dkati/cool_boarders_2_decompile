
void Font_ClearAll(void) {
    s32 i;

    g_FontCount = 0;
    for (i = 0; i < 8; i++) {
        g_Fonts[i].unk20 = 0;
        g_Fonts[i].unk22 = 0;
        g_Fonts[i].unk24 = -1;
        g_Fonts[i].unk28 = -1;
        g_Fonts[i].unk2C = -1;
        g_Fonts[i].unk30 = -1;
    }
}
