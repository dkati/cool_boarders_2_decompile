extern u32 sd_comb_800A4DE8;
extern s16 sd_comb_800A4DEC;

#ifdef NON_MATCHING
/* Every 4th call: upload the next of two frames (a palette and a 16x64
   image) from the data at d */
void s_comb_80081184(u32 *d) {
    RECT r;
    u32 *p;

    if (++sd_comb_800A4DE8 >= 4) {
        sd_comb_800A4DE8 = 0;
        r.x = 0x320;
        r.y = 0x1C3;
        r.w = 16;
        r.h = 1;
        p = d + d[sd_comb_800A4DEC + 1];
        LoadImage(&r, p + 5);
        r.x = 0x2F0;
        r.y = 0x100;
        r.w = 16;
        r.h = 0x40;
        LoadImage(&r, p + 16);
        sd_comb_800A4DEC = (sd_comb_800A4DEC + 1) % 2;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80081184);
#endif
