extern ShBlock3BF4 *sd_comb_800A5D4C;

/* Restore the 0x3BF4-byte block at 0xcc4 of the rider */
s32 s_comb_80075020(void *p) {
    *(ShBlock3BF4 *)((u8 *)p + 0xcc4) = *sd_comb_800A5D4C;
    return sizeof(ShBlock3BF4);
}
