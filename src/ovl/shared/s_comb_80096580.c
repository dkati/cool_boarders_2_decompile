extern SVECTOR sd_comb_800A5AF8; /* the angle sd_comb_800A5D70 was made from */
extern SVECTOR sd_comb_800A5D98;
extern MATRIX sd_comb_800A5D70;

/* Rotate v0 into v1 by the angle sd_comb_800A5D98 (matrix cached) */
void s_comb_80096580(SVECTOR *v0, SVECTOR *v1) {
    if (sd_comb_800A5AF8.vx != sd_comb_800A5D98.vx || sd_comb_800A5AF8.vy != sd_comb_800A5D98.vy ||
        sd_comb_800A5AF8.vz != sd_comb_800A5D98.vz) {
        sd_comb_800A5AF8 = sd_comb_800A5D98;
        sd_comb_800A5D70 = D_80058E20;
        RotMatrix(&sd_comb_800A5D98, &sd_comb_800A5D70);
    }
    PushMatrix();
    ApplyMatrixSV(&sd_comb_800A5D70, v0, v1);
    PopMatrix();
}
