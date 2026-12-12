extern SPRT *sd_comb_800A4D08;    /* the picture set: sprites */
extern DR_MODE *sd_comb_800A4D0C; /* and their draw modes */
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

/* Draw the last picture of the set (17) */
void s_comb_80076814(ShWidget *w) {
    u8 *ot = (u8 *)w->unk4 + 0xC;

    s_comb_80096CF4(ot, &sd_comb_800A4D08[17]);
    s_comb_80096D78(ot, &sd_comb_800A4D0C[17]);
}
