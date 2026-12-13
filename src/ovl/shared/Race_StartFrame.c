extern void GsSetWorkBase();
extern u8 *sd_comb_800A4A20[2];

/* Start a frame: packet area of the active buffer, clear each player's OT */
void Race_StartFrame(void) {
    s32 buf = GsGetActiveBuff();
    s32 i;

    GsSetWorkBase(sd_comb_800A4A20[buf]);
    for (i = 0; i < 1; i++) {
        sd_comb_800A5D0C[i] = &sd_comb_800A49E4[i][buf];
        ClearOTagR(sd_comb_800A5D0C[i]->org, 0x800);
    }
}
