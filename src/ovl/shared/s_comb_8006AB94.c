extern s32 sd_comb_8009A680; /* 0 or -1, flips every 10 calls */
extern s32 sd_comb_8009A684; /* calls left until the next flip */
extern void s_comb_800767C4();

void s_comb_8006AB94(s32 arg0, s32 paused) {
    if (sd_comb_8009A680 != 0) {
        s_comb_800767C4(arg0);
    }
    if (paused == 0) {
        if (--sd_comb_8009A684 == 0) {
            sd_comb_8009A684 = 10;
            sd_comb_8009A680 = -(sd_comb_8009A680 == 0);
        }
    }
}
