extern u8 sd_comb_800A57F0[];
extern s32 sd_comb_800A5AEC;
extern s32 sd_comb_800A5ED8;
extern s32 sd_comb_800A5B20;
extern s32 sd_comb_800A5B24;
extern s32 sd_comb_800A5B28;
extern s32 sd_comb_800A5B2C;

/* Set up the screen clip rectangle around the geometry offset */
void s_comb_80095448(s32 a0, s32 a1) {
    long ox, oy;
    s32 hw, hh;

    sd_comb_800A5AEC = a0;
    sd_comb_800A5ED8 = a1;
    ReadGeomOffset(&ox, &oy);
    hw = D_80058E10 / 2;
    sd_comb_800A5B20 = ox - hw;
    sd_comb_800A5B28 = ox + hw;
    hh = D_80058E18 / 2;
    sd_comb_800A5B24 = oy - hh;
    sd_comb_800A5B2C = oy + hh;
    InitClip(sd_comb_800A57F0, D_80058E10, D_80058E18, ReadGeomScreen(), 0, 0x7FFF);
}
