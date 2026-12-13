typedef struct {
    s32 count;
    s32 list;
} TrackCameras;
extern TrackCameras g_TrackCameras[]; /* of each course */
extern u16 g_TrackCameraReplay;
extern s32 g_TrackCameraCount;
extern s32 g_TrackCameraList; /* a pointer in 4 bytes, as in the table */
extern s32 g_TrackCameraFrame;
extern s32 g_TrackCameraTime;
extern s16 g_TrackCameraMirror;

#ifdef NON_MATCHING
void TrackCamera_Start(s16 arg0) {
    g_TrackCameraFrame = 0;
    g_TrackCameraTime = 0;
    g_TrackCameraMirror = arg0;
    g_TrackCameraReplay++;
    g_TrackCameraList = g_TrackCameras[g_Race->course].list;
    g_TrackCameraCount = g_TrackCameras[g_Race->course].count;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrackCamera_Start);
#endif
