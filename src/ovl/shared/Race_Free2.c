/* for: bp hp omt sbc1 tm */
extern void *g_Cameras2[1];
extern void *sd_bp_8009E928[1][2];
extern void *sd_bp_8009E92C[1][2];
extern void *sd_comb_800A4A2C;
extern void SnowSpray_Free();
extern void s_comb_80079B90();

/* Free the riders' memory and the race's blocks */
void Race_Free2(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        SnowSpray_Free(*(void **)(g_Riders[i] + RIDER_SPRAY));
        Heap_Free(g_Cameras2[i]);
        Heap_Free(g_Riders[i]);
    }
    for (i = 0; i < 1; i++) {
        Heap_Free(sd_bp_8009E928[i][0]);
        Heap_Free(sd_bp_8009E92C[i][0]);
    }
    Heap_Free(sd_comb_800A4A2C);
    s_comb_80079B90();
}
