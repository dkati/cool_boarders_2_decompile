typedef ShSet12 S80074D0C_B;
extern S80074D0C_B g_AllSectionTimes[];

void RespawnSpots_Select(s32 i) {
    g_RespawnSpots = &g_AllRespawnSpots[i];
    g_SectionTimes = &g_AllSectionTimes[i];
}
