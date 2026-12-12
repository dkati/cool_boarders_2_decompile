/* for: bp comb free hp omt sbc1 sbc2 tm vs */
typedef struct {
    s16 unk0, unk2, unk4;
} S80070CC4;
extern S80070CC4 sd_comb_8009A890[][2];
extern s32 sd_comb_800A4B90;
extern s32 sd_comb_800A4B94;
extern s32 sd_comb_800A4B98;
extern s32 sd_comb_800A4B9C;
extern S80070CC4 *sd_comb_800A4BA0;
extern s32 sd_comb_800A5D10;
extern s32 sd_comb_800A5D20;
extern s32 sd_comb_800A5D30;
extern void s_comb_80072164();
#ifdef OVL_BP
extern s32 D_8009FE70;
#endif

/* Set up the course's two start entries and race counters */
void s_comb_80070CC4(void) {
    S80070CC4 *e;
    s32 i;

    sd_comb_800A4B90 = 0;
    e = sd_comb_800A4BA0 = sd_comb_8009A890[sd_comb_800A5D5C->unk14];
    for (i = 0; i < 2; i++) {
        e->unk4 = ~e->unk0 >> 31;
        e++;
    }
    sd_comb_800A4B94 = 0;
    sd_comb_800A4B98 = -1;
    sd_comb_800A4B9C = 0;
    sd_comb_800A5D10 = 0;
    switch (sd_comb_800A5D5C->unk14) {
    case 0:
        sd_comb_800A5D20 = 1;
        sd_comb_800A5D30 = 1;
        break;
    case 1:
        sd_comb_800A5D20 = 1;
        sd_comb_800A5D30 = 4;
        break;
    case 10:
        sd_comb_800A5D20 = 3;
        sd_comb_800A5D30 = 3;
        break;
    case 14:
        sd_comb_800A5D20 = 0x4C;
        sd_comb_800A5D30 = 0x4C;
        break;
    default:
        sd_comb_800A5D20 = 1;
        sd_comb_800A5D30 = 4;
        break;
    }
#ifdef OVL_BP
    D_8009FE70 = 0;
#endif
    s_comb_80072164();
}
