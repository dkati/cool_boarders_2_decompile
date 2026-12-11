extern void *sd_comb_8009FFB8[2];
extern void *sd_comb_800A4A0C[1][2];
extern void *sd_comb_800A4A10[1][2];
extern void *sd_comb_800A4A2C;
extern void s_comb_8007AC50();
extern void s_comb_80079B90();

/* Free the riders' memory and the race's blocks */
void s_comb_8005B808(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        s_comb_8007AC50(*(void **)(sd_comb_800A5B10[i] + 0x4914));
        func_8001F378(sd_comb_8009FFB8[i]);
        func_8001F378(sd_comb_800A5B10[i]);
    }
    for (i = 0; i < 1; i++) {
        func_8001F378(sd_comb_800A4A0C[i][0]);
        func_8001F378(sd_comb_800A4A10[i][0]);
    }
    func_8001F378(sd_comb_800A4A2C);
    s_comb_80079B90();
}
