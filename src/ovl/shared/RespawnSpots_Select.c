typedef ShSet12 SectionTimes;


void RespawnSpots_Select(s32 i) {
    g_RespawnSpots = &g_AllRespawnSpots[i];
    g_SectionTimes = &g_AllSectionTimes[i];
}
