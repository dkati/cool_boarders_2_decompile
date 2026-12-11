extern s32 sd_comb_8009FFB0;

/* Count sd_comb_8009FFB0 up while it runs (a negative value means stopped) */
void s_comb_8005B9E4(void) {
    if (sd_comb_8009FFB0 >= 0) {
        sd_comb_8009FFB0++;
    }
}
