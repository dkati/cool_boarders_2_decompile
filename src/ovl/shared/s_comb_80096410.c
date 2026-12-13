/* Rotate v0 into v1 by the inverse world rotation (matrix cached) */
void s_comb_80096410(SVECTOR *v0, SVECTOR *v1) {
    if (sd_comb_800A5AF8.vx != sd_comb_800A5D98.vx || sd_comb_800A5AF8.vy != sd_comb_800A5D98.vy ||
        sd_comb_800A5AF8.vz != sd_comb_800A5D98.vz) {
        sd_comb_800A5EB8 = g_IdentityMatrix;
        sd_comb_800A5AF8.vx = -sd_comb_800A5D98.vx;
        sd_comb_800A5AF8.vy = -sd_comb_800A5D98.vy;
        sd_comb_800A5AF8.vz = -sd_comb_800A5D98.vz;
        RotMatrix(&sd_comb_800A5AF8, &sd_comb_800A5EB8);
        sd_comb_800A5AF8 = sd_comb_800A5D98;
    }
    PushMatrix();
    ApplyMatrixSV(&sd_comb_800A5EB8, v0, v1);
    PopMatrix();
}
