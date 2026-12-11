extern u16 sd_comb_8009FF58[16];

/* Pad button bits, in the order the game uses them */
void s_comb_800967EC(void) {
    sd_comb_8009FF58[0] = 0x1000;
    sd_comb_8009FF58[1] = 0x4000;
    sd_comb_8009FF58[2] = 0x8000;
    sd_comb_8009FF58[3] = 0x2000;
    sd_comb_8009FF58[4] = 0x10;
    sd_comb_8009FF58[5] = 0x40;
    sd_comb_8009FF58[6] = 0x80;
    sd_comb_8009FF58[7] = 0x20;
    sd_comb_8009FF58[8] = 0x200;
    sd_comb_8009FF58[9] = 0x400;
    sd_comb_8009FF58[10] = 0x100;
    sd_comb_8009FF58[11] = 8;
    sd_comb_8009FF58[12] = 2;
    sd_comb_8009FF58[13] = 4;
    sd_comb_8009FF58[14] = 1;
    sd_comb_8009FF58[15] = 0x800;
}
