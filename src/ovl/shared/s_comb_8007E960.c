extern u16 sd_comb_8009C588[5][6];

#ifdef NON_MATCHING
/* VRAM animation settings for scene n (0-4) */
void s_comb_8007E960(u32 n) {
    u16 a, b, c, d, e, f;

    if (n >= 5) {
        n = 0;
    }
    sd_comb_8009FF58[0] = 0x1000;
    sd_comb_8009FF58[1] = 0x4000;
    sd_comb_8009FF58[2] = 0x8000;
    sd_comb_8009FF58[3] = 0x2000;
    sd_comb_8009FF58[8] = 0x200;
    sd_comb_8009FF58[9] = 0x400;
    sd_comb_8009FF58[10] = 0x100;
    sd_comb_8009FF58[13] = 4;
    sd_comb_8009FF58[14] = 1;
    a = sd_comb_8009C588[n][0];
    b = sd_comb_8009C588[n][1];
    c = sd_comb_8009C588[n][2];
    d = sd_comb_8009C588[n][3];
    e = sd_comb_8009C588[n][4];
    f = sd_comb_8009C588[n][5];
    sd_comb_8009FF58[15] = 0x800;
    sd_comb_8009FF58[7] = a;
    sd_comb_8009FF58[5] = b;
    sd_comb_8009FF58[4] = c;
    sd_comb_8009FF58[6] = d;
    sd_comb_8009FF58[11] = e;
    sd_comb_8009FF58[12] = f;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E960);
#endif
