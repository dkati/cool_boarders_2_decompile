typedef struct {
    s32 unk0;
    s32 x;
    u8 pad8[0xC];
} S8006C8F8; /* 0x14 */
extern S8006C8F8 sd_comb_8009A6D8[], sd_comb_8009A700[], sd_comb_8009A764[];
extern S8006C8F8 sd_comb_8009A7DC[], sd_comb_8009A818[], sd_comb_8009A868[];
extern s32 sd_comb_800A4B68;
extern s32 sd_comb_800A4B6C;      /* number of tables */
extern S8006C8F8 *sd_comb_800A4B70[2];
extern s32 sd_comb_800A4B78[2];   /* entries in each */

/* Course c's extra path tables (mirrored when mirror is -1) */
void s_comb_8006C8F8(s32 c, s32 mirror) {
    s32 i;
    s32 j;

    switch (c) {
    case 0:
    case 9:
    case 15:
        sd_comb_800A4B68 = 0x7FFF;
        break;
    default:
        sd_comb_800A4B68 = 0x200;
        break;
    }
    switch (c) {
    case 3:
        sd_comb_800A4B70[0] = sd_comb_8009A6D8;
        sd_comb_800A4B78[0] = 2;
        sd_comb_800A4B78[1] = 0;
        sd_comb_800A4B6C = 1;
        break;
    case 5:
        sd_comb_800A4B70[0] = sd_comb_8009A700;
        sd_comb_800A4B70[1] = sd_comb_8009A764;
        sd_comb_800A4B78[1] = 6;
        sd_comb_800A4B78[0] = 5;
        sd_comb_800A4B6C = 2;
        break;
    case 9:
        sd_comb_800A4B70[0] = sd_comb_8009A7DC;
        sd_comb_800A4B78[0] = 3;
        sd_comb_800A4B78[1] = 0;
        sd_comb_800A4B6C = 1;
        break;
    case 15:
        sd_comb_800A4B70[0] = sd_comb_8009A818;
        sd_comb_800A4B70[1] = sd_comb_8009A868;
        sd_comb_800A4B78[0] = 4;
        sd_comb_800A4B78[1] = 2;
        sd_comb_800A4B6C = 2;
        break;
    default:
        sd_comb_800A4B78[0] = 0;
        sd_comb_800A4B78[1] = 0;
        sd_comb_800A4B6C = 0;
        break;
    }
    if (mirror == -1) {
        for (i = 0; i < sd_comb_800A4B6C; i++) {
            for (j = 0; j < sd_comb_800A4B78[i]; j++) {
                sd_comb_800A4B70[i][j].x = -sd_comb_800A4B70[i][j].x;
            }
        }
    }
}
