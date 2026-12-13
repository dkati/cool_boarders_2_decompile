/* for: free vs */
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
extern u8 *sd_free_800A296C;
extern u8 *sd_free_800A2970;
extern s32 Heap_Free(void *ptr);

/* Free the moving course parts and the second rider's models
   (s_comb_80063D2C) */
void s_free_80063850(void) {
    Heap_Free(sd_comb_800A5B04);
    Heap_Free(sd_comb_800A5D18);
    Heap_Free(sd_free_800A296C);
    Heap_Free(sd_free_800A2970);
}
