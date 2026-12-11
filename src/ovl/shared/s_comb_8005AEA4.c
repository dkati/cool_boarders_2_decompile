/* Free the blocks listed in words 2..15 of h that lie below h[1] */
void s_comb_8005AEA4(u32 *h) {
    s32 i;

    if (D_800570C8.mode < 2) {
        if (D_800570C8.mode >= 0) {
            for (i = 2; i < 16; i++) {
                if (h[i] != 0 && h[i] < h[1]) {
                    func_8001F378((void *)h[i]);
                }
            }
        }
    }
}
