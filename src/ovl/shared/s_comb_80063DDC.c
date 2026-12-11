extern u8 sd_comb_8009827C[];
extern s32 sd_comb_800A5AE4;
extern void *sd_comb_800A5D1C;
extern s32 sd_comb_800A5D38;
extern s32 sd_comb_800A5D3C;
extern s32 sd_comb_800A5D40;
extern s32 sd_comb_800A5D48;
extern s32 sd_comb_800A5DA0;

void s_comb_80063DDC(void) {
    sd_comb_800A5AE4 = 0;
    sd_comb_800A5D40 = 0;
    sd_comb_800A5D48 = 0;
    sd_comb_800A5DA0 = 0;
    sd_comb_800A5D38 = 0;
    sd_comb_800A5D3C = 0;
    sd_comb_800A5D1C = sd_comb_8009827C;
}
