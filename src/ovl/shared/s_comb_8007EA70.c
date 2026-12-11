extern s32 sd_comb_800A4D80;
extern s32 sd_comb_800A4D84[8];
extern s32 sd_comb_800A4DA4[8];

void s_comb_8007EA70(s32 arg0) {
    s16 i;

    for (i = 0; i < 8; i++) {
        sd_comb_800A4D84[i] = 0;
        sd_comb_800A4DA4[i] = 0;
    }
    sd_comb_800A4D80 = arg0;
}
