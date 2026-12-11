/* Allocate the three blocks freed by s_comb_80076F58. -1 = ok, 0 = no memory */
s32 s_comb_80076EF8(void) {
    if ((sd_comb_800A4D10 = func_8001F1A0(0xB4)) == NULL) {
        return 0;
    }
    if ((sd_comb_800A4D14 = func_8001F1A0(0x6C)) == NULL) {
        return 0;
    }
    if ((sd_comb_800A4D18 = func_8001F1A0(0x24)) == NULL) {
        return 0;
    }
    return -1;
}
