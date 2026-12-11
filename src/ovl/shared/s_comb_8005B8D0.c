extern void func_8002F750();
extern u8 *sd_comb_800A4A20[2];

/* Start a frame: packet area of the active buffer, clear each player's OT */
void s_comb_8005B8D0(void) {
    s32 buf = GsGetActiveBuff();
    s32 i;

    func_8002F750(sd_comb_800A4A20[buf]);
    for (i = 0; i < 1; i++) {
        sd_comb_800A5D0C[i] = &sd_comb_800A49E4[i][buf];
        ClearOTagR(sd_comb_800A5D0C[i]->org, 0x800);
    }
}
