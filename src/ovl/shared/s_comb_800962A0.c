/* Rotate v0 into v1 by the inverse world rotation (matrix cached) */
void s_comb_800962A0(VECTOR *v0, VECTOR *v1) {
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
    ApplyMatrixLV(&sd_comb_800A5EB8, v0, v1);
    PopMatrix();
}
