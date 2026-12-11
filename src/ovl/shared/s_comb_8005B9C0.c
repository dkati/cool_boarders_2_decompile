extern s32 sd_comb_8009FFB0;

/* Stop the counter sd_comb_8009FFB0 at 0 if it is not running */
void s_comb_8005B9C0(void) {
    if (sd_comb_8009FFB0 < 0) {
        sd_comb_8009FFB0 = 0;
    }
}
