typedef ShSet12 SectionTimes;
extern SectionTimes g_AllSectionTimes[];

void RespawnSpots_Select(s32 i) {
    g_RespawnSpots = &g_AllRespawnSpots[i];
    g_SectionTimes = &g_AllSectionTimes[i];
}
