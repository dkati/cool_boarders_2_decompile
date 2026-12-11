extern s16 sd_comb_8009C5C8;
extern u32 sd_comb_800A54B0[];

/* Every 2nd call: rotate the 32x0x60 VRAM area at (0x360,0x100) one 2 columns left
   (save the first 2 columns, move the rest, put them back at the end) */
void s_comb_800810C4(void) {
    RECT r;

    if (++sd_comb_8009C5C8 >= 2) {
        r.x = 0x360;
        r.y = 0x100;
        r.w = 2;
        r.h = 0x60;
        StoreImage(&r, sd_comb_800A54B0);
        r.x = 0x360 + 2;
        r.w = 32 - 2;
        MoveImage(&r, 0x360, 0x100);
        r.x = 0x360 + 32 - 2;
        r.w = 2;
        LoadImage(&r, sd_comb_800A54B0);
        sd_comb_8009C5C8 = 0;
    }
}
