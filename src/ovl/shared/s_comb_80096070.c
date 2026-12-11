void s_comb_80096070(void) {
    s32 i;

    sd_comb_800A5B30 = 0;
    for (i = 0; i < 8; i++) {
        sd_comb_800A5B38[i].unk20 = 0;
        sd_comb_800A5B38[i].unk22 = 0;
        sd_comb_800A5B38[i].unk24 = -1;
        sd_comb_800A5B38[i].unk28 = -1;
        sd_comb_800A5B38[i].unk2C = -1;
        sd_comb_800A5B38[i].unk30 = -1;
    }
}
