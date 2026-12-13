/* for: bp hp omt sbc1 tm */
extern void *g_Cameras2[1];
extern void *g_DrawTableMemory2[1][2];
extern void *g_DrawTableMemoryB2[1][2];
extern void *g_PiecesDrawn;
extern void SnowSpray_Free();
extern void Sky_Free();

/* Free the riders' memory and the race's blocks */
void Race_Free2(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        SnowSpray_Free(*(void **)(g_Riders[i] + RIDER_SPRAY));
        Heap_Free(g_Cameras2[i]);
        Heap_Free(g_Riders[i]);
    }
    for (i = 0; i < 1; i++) {
        Heap_Free(g_DrawTableMemory2[i][0]);
        Heap_Free(g_DrawTableMemoryB2[i][0]);
    }
    Heap_Free(g_PiecesDrawn);
    Sky_Free();
}
