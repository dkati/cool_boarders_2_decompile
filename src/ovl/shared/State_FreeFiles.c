/* Free the files of the race before (words 2 to 15 of the state) that lie
   below its end (word 1) */
void State_FreeFiles(u32 *h) {
    s32 i;

    if (g_SetupBlock.mode < 2) {
        if (g_SetupBlock.mode >= 0) {
            for (i = 2; i < 16; i++) {
                if (h[i] != 0 && h[i] < h[1]) {
                    Heap_Free(FROM32(void *, h[i]));
                }
            }
        }
    }
}
