extern s32 D_80058E10; /* screen width */
extern s32 D_80058E18; /* screen height */
/* view centre and rectangles; 0x800A4A20 is also used as two buffer pointers
   (Race_StartFrame) */
extern s16 sd_comb_800A4A14[10];

/* Screen layout: the view centre, then the view rectangles (x, y, w, h).
   1: split left/right, 2: split top/bottom, other: one full view */
void Screen_SetLayout(s32 split) {
    switch (split) {
    case 1:
        sd_comb_800A4A14[0] = D_80058E10 / 4;
        sd_comb_800A4A14[1] = D_80058E18 / 2;
        sd_comb_800A4A14[2] = D_80058E10 * 3 / 4;
        sd_comb_800A4A14[3] = D_80058E18 / 2;
        sd_comb_800A4A14[2] = 0;
        sd_comb_800A4A14[3] = 0;
        sd_comb_800A4A14[4] = D_80058E10 / 2;
        sd_comb_800A4A14[5] = D_80058E18;
        sd_comb_800A4A14[6] = D_80058E10 / 2;
        sd_comb_800A4A14[7] = 0;
        sd_comb_800A4A14[8] = D_80058E10 / 2;
        sd_comb_800A4A14[9] = D_80058E18;
        break;
    case 2:
        sd_comb_800A4A14[0] = D_80058E10 / 2;
        sd_comb_800A4A14[1] = D_80058E18 / 4;
        sd_comb_800A4A14[2] = D_80058E10 / 2;
        sd_comb_800A4A14[3] = D_80058E18 * 3 / 4;
        sd_comb_800A4A14[2] = 0;
        sd_comb_800A4A14[3] = 0;
        sd_comb_800A4A14[4] = D_80058E10;
        sd_comb_800A4A14[5] = D_80058E18 / 2;
        sd_comb_800A4A14[6] = 0;
        sd_comb_800A4A14[7] = D_80058E18 / 2;
        sd_comb_800A4A14[8] = D_80058E10;
        sd_comb_800A4A14[9] = D_80058E18 / 2;
        break;
    default:
        sd_comb_800A4A14[2] = 0;
        sd_comb_800A4A14[3] = 0;
        sd_comb_800A4A14[0] = D_80058E10 / 2;
        sd_comb_800A4A14[1] = D_80058E18 / 2;
        sd_comb_800A4A14[4] = D_80058E10;
        sd_comb_800A4A14[5] = D_80058E18;
        break;
    }
}
