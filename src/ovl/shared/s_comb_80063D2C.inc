/* Room for the moving course parts: 16 bytes for each of one kind, 80 for
   each of the other. Returns 0 if there is none left. */
static s32 s_comb_80063D2C_rooms(void **a, void **b) {
    u32 n = *(u16 *)(sd_comb_800A4AA8 + 4);

    *a = func_8001F1A0(*(s32 *)(sd_comb_800A4AA4 + 8) * 0x10);
    if (*a == NULL) {
        return 0;
    }
    *b = func_8001F1A0(n * 0x50);
    return *b != NULL ? -1 : 0;
}
