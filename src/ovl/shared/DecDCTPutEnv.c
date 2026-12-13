extern u32 sd_mode_sel_800704E8[];
extern u32 sd_mode_sel_800704EC[16];
extern u32 sd_mode_sel_8007052C[16];
extern u32 sd_mode_sel_8007056C[];
extern void MDEC_in();

/* Set the MDEC quantisation tables from t and send them */
u32 *DecDCTPutEnv(u32 *t) {
    u32 *save = t;
    u32 *d;
    s32 i;

    d = sd_mode_sel_800704EC;
    for (i = 15; i != -1; i--) {
        *d++ = *t++;
    }
    d = sd_mode_sel_8007052C;
    t = save + 16;
    for (i = 15; i != -1; i--) {
        *d++ = *t++;
    }
    MDEC_in(sd_mode_sel_800704E8, 0x20);
    MDEC_in(sd_mode_sel_8007056C, 0x20);
    return save;
}
