#ifdef NON_MATCHING
/* Put the two saved palette rows back into VRAM (mode 1 and 2: other order) */
void s_comb_80080938(s16 mode) {
    RECT r;
    u32 *p;

    r.x = 0x300;
    r.y = 0x1C7;
    r.w = 16;
    r.h = 1;
    if (mode == 1) {
        p = sd_comb_800A50C8;
    } else if (mode == 2) {
        LoadImage(&r, sd_comb_800A5088);
        r.x = 0x310;
        LoadImage(&r, sd_comb_800A5088 + 16);
        return;
    } else {
        p = sd_comb_800A5088;
    }
    LoadImage(&r, p);
    r.x = 0x310;
    LoadImage(&r, sd_comb_800A5088);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80080938);
#endif
