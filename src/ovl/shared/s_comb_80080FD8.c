extern u32 sd_comb_800A51B0[];

#ifdef NON_MATCHING
/* Every 2nd call: scroll the 24x128 VRAM area at (744,256) down by 8 lines */
void s_comb_80080FD8(void) {
    RECT r;
    s16 i;

    if (++sd_comb_8009C5C4.c1 >= 2) {
        r.x = 0x2E8;
        r.y = 0x178;
        r.w = 0x18;
        r.h = 8;
        StoreImage(&r, sd_comb_800A51B0);
        for (i = 0; i < 15; i++) {
            r.y = (15 - i) * 8 + 0xF8;
            MoveImage(&r, 0x2E8, (15 - i) * 8 + 0x100);
        }
        r.y = 0x100;
        LoadImage(&r, sd_comb_800A51B0);
        sd_comb_8009C5C4.c1 = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80080FD8);
#endif
