extern u32 sd_comb_800A5088[];

/* Save two 16-colour palettes from VRAM (768,455) and (784,455) */
void s_comb_800808C8(void) {
    RECT r;

    r.x = 0x300;
    r.y = 0x1C7;
    r.w = 16;
    r.h = 1;
    StoreImage(&r, sd_comb_800A5088);
    r.x = 0x310;
    StoreImage(&r, sd_comb_800A5088 + 16);
    DrawSync(0);
}
