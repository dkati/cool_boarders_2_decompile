typedef struct {
    s32 v;
    s32 pad;
} TrackCameraEntry; /* two interleaved tables: 8009FEC0 and 8009FEC4 */
extern TrackCameraEntry g_TrackCameraCounts[];
extern TrackCameraEntry g_TrackCameraLists[];
extern u16 g_TrackCameraReplay;
extern s32 g_TrackCameraCount;
extern s32 g_TrackCameraList;
extern s32 g_TrackCameraFrame;
extern s32 g_TrackCameraTime;
extern s16 g_TrackCameraMirror;

#ifdef NON_MATCHING
void TrackCamera_Start(s16 arg0) {
    g_TrackCameraFrame = 0;
    g_TrackCameraTime = 0;
    g_TrackCameraMirror = arg0;
    g_TrackCameraReplay++;
    g_TrackCameraList = g_TrackCameraLists[g_Race->course].v;
    g_TrackCameraCount = g_TrackCameraCounts[g_Race->course].v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrackCamera_Start);
#endif
