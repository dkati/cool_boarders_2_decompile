/* for: bp hp omt sbc1 tm */
extern void *sd_bp_8009D670[1];
extern void *sd_bp_8009E928[1][2];
extern void *sd_bp_8009E92C[1][2];
extern void *sd_comb_800A4A2C;
extern void s_comb_8007AC50();
extern void s_comb_80079B90();

/* Free the riders' memory and the race's blocks */
void s_bp_8005B720(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        s_comb_8007AC50(*(void **)(sd_comb_800A5B10[i] + RO(0x4914)));
        func_8001F378(sd_bp_8009D670[i]);
        func_8001F378(sd_comb_800A5B10[i]);
    }
    for (i = 0; i < 1; i++) {
        func_8001F378(sd_bp_8009E928[i][0]);
        func_8001F378(sd_bp_8009E92C[i][0]);
    }
    func_8001F378(sd_comb_800A4A2C);
    s_comb_80079B90();
}
