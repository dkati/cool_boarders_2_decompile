typedef struct {
    s16 x, y, w, h;
} S80068788_R;
extern s32 g_StCdWaiting;
extern u32 *g_MovieSlices[2];
extern s32 g_MovieSliceUsed;
extern S80068788_R g_MovieAreas[2];
extern s32 g_MovieAreaUsed;
extern S80068788_R g_MovieSliceRect;
extern s32 g_MovieFrameDone;
extern void StCdInterrupt();
extern void DecDCTout();

#ifdef NON_MATCHING
/* MDEC "decoded" callback: start decoding the next slice into the other
   buffer, and load the finished one into VRAM; at the end of the frame,
   switch the display area and mark the frame done */
void Movie_OnDecoded(void) {
    S80068788_R r;
    s32 old;

    if (g_StCdWaiting != 0) {
        StCdInterrupt();
        g_StCdWaiting = 0;
    }
    r = g_MovieSliceRect;
    old = g_MovieSliceUsed;
    g_MovieSliceUsed = g_MovieSliceUsed == 0;
    g_MovieSliceRect.x += g_MovieSliceRect.w;
    if (g_MovieSliceRect.x < g_MovieAreas[g_MovieAreaUsed].x
                                 + g_MovieAreas[g_MovieAreaUsed].w) {
        DecDCTout(g_MovieSlices[g_MovieSliceUsed],
                            g_MovieSliceRect.w * g_MovieSliceRect.h / 2);
    } else {
        g_MovieFrameDone = 1;
        g_MovieAreaUsed = g_MovieAreaUsed == 0;
        g_MovieSliceRect.x = g_MovieAreas[g_MovieAreaUsed].x;
        g_MovieSliceRect.y = g_MovieAreas[g_MovieAreaUsed].y;
    }
    LoadImage((RECT *)&r, g_MovieSlices[old]);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Movie_OnDecoded);
#endif
