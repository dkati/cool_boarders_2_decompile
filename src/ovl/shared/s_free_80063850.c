/* for: free vs */
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
extern u8 *sd_free_800A296C;
extern u8 *sd_free_800A2970;
extern s32 func_8001F378(void *ptr);

/* Free the moving course parts and the second rider's models
   (s_comb_80063D2C) */
void s_free_80063850(void) {
    func_8001F378(sd_comb_800A5B04);
    func_8001F378(sd_comb_800A5D18);
    func_8001F378(sd_free_800A296C);
    func_8001F378(sd_free_800A2970);
}
