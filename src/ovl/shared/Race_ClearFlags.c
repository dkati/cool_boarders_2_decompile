extern u8 g_RecordPathText[];
extern void *g_RecordPath;  /* where the makers' recording tool wrote; nothing reads it */
extern s32 sd_comb_800A5D38;
extern s32 g_StartR1Switch;
extern s32 sd_comb_800A5D40;
extern s32 sd_comb_800A5D48;
extern s32 sd_comb_800A5DA0;

void Race_ClearFlags(void) {
    g_RaceFlags = 0;
    sd_comb_800A5D40 = 0;
    sd_comb_800A5D48 = 0;
    sd_comb_800A5DA0 = 0;
    sd_comb_800A5D38 = 0;
    g_StartR1Switch = 0;
    g_RecordPath = g_RecordPathText;
}
