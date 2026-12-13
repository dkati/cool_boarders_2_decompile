/* for: comb free sbc2 vs */
#ifdef OVL_SBC2
#define RACE_BLOCKS g_Cameras2
#define RACE_BUF0 g_DrawTableMemory2
#define RACE_BUF1 g_DrawTableMemoryB2
#else
#define RACE_BLOCKS g_Cameras
#define RACE_BUF0 g_DrawTableMemory
#define RACE_BUF1 g_DrawTableMemoryB
#endif
#ifdef OVL_VS
#define RACE_BUFS 2
#else
#define RACE_BUFS 1
#endif
extern void *RACE_BLOCKS[RIDERS];
extern void *RACE_BUF0[RACE_BUFS][2];
extern void *RACE_BUF1[RACE_BUFS][2];
extern void *g_PiecesDrawn;
extern void SnowSpray_Free();
extern void Sky_Free();

/* Free the riders' memory and the race's blocks */
void Race_Free(void) {
    s32 i;

    for (i = 0; i < RIDERS; i++) {
        SnowSpray_Free(*(void **)(g_Riders[i] + RIDER_SPRAY));
        Heap_Free(RACE_BLOCKS[i]);
        Heap_Free(g_Riders[i]);
    }
    for (i = 0; i < RACE_BUFS; i++) {
        Heap_Free(RACE_BUF0[i][0]);
        Heap_Free(RACE_BUF1[i][0]);
    }
    Heap_Free(g_PiecesDrawn);
    Sky_Free();
}
#undef RACE_BLOCKS
#undef RACE_BUF0
#undef RACE_BUF1
#undef RACE_BUFS
