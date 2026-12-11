extern u32 sd_mode_sel_800704EC[16];
extern u32 sd_mode_sel_8007052C[16];
extern u32 sd_mode_sel_80070570[32];

/* Copy the MDEC default tables (two quantisation tables and the DCT
   matrix) into t */
u32 *s_mode_sel_8006EFDC(u32 *t) {
    u32 *d;
    u32 *s;
    s32 i;

    d = t;
    s = sd_mode_sel_800704EC;
    for (i = 15; i != -1; i--) {
        *d++ = *s++;
    }
    d = t + 16;
    s = sd_mode_sel_8007052C;
    for (i = 15; i != -1; i--) {
        *d++ = *s++;
    }
    d = t + 32;
    s = sd_mode_sel_80070570;
    for (i = 31; i != -1; i--) {
        *d++ = *s++;
    }
    return t;
}
