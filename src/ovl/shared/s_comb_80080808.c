extern u32 sd_comb_800A4F40[];

#ifdef NON_MATCHING
/* Every 2nd call: rotate the 12x0x29 VRAM area at (0x3F2,0x10B) one 2 columns left
   (save the first 2 columns, move the rest, put them back at the end) */
void s_comb_80080808(void) {
    RECT r;

    if (++sd_comb_8009C5C4.c0 >= 2) {
        r.x = 0x3F2;
        r.y = 0x10B;
        r.w = 2;
        r.h = 0x29;
        StoreImage(&r, sd_comb_800A4F40);
        r.x = 0x3F2 + 2;
        r.w = 12 - 2;
        MoveImage(&r, 0x3F2, 0x10B);
        r.x = 0x3F2 + 12 - 2;
        r.w = 2;
        LoadImage(&r, sd_comb_800A4F40);
        sd_comb_8009C5C4.c0 = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80080808);
#endif
