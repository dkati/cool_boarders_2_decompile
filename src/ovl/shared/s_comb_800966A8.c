/* Set the world rotation (each angle wrapped to -2048..2047) */
void s_comb_800966A8(SVECTOR *r) {
    sd_comb_800A5D98.vx = 0;
    sd_comb_800A5D98.vy = 0;
    sd_comb_800A5D98.vz = 0;
    sd_comb_800A5AF8 = sd_comb_800A5D98;
    sd_comb_800A5D70 = g_IdentityMatrix;
    sd_comb_800A5EB8 = g_IdentityMatrix;
    sd_comb_800A5D98 = *r;
    sd_comb_800A5D98.vx = (sd_comb_800A5D98.vx << 20) >> 20;
    sd_comb_800A5D98.vy = (sd_comb_800A5D98.vy << 20) >> 20;
    sd_comb_800A5D98.vz = (sd_comb_800A5D98.vz << 20) >> 20;
}
