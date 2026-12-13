typedef ShSet12 S80074D0C_B;
extern S80074D0C_B sd_comb_8009C440[];

void RespawnSpots_Select(s32 i) {
    g_RespawnSpots = &g_AllRespawnSpots[i];
    sd_comb_800A5AE0 = &sd_comb_8009C440[i];
}
