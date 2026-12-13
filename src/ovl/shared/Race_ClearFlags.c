extern u8 g_RecordPathText[];
extern void *g_RecordPath;  /* where the makers' recording tool wrote; nothing reads it */
extern s32 g_UnusedFlag1;
extern s32 g_StartR1Switch;
extern s32 g_UnusedFlag2;
extern s32 g_UnusedFlag3;
extern s32 g_UnusedFlag4;

void Race_ClearFlags(void) {
    g_RaceFlags = 0;
    g_UnusedFlag2 = 0;
    g_UnusedFlag3 = 0;
    g_UnusedFlag4 = 0;
    g_UnusedFlag1 = 0;
    g_StartR1Switch = 0;
    g_RecordPath = g_RecordPathText;
}
