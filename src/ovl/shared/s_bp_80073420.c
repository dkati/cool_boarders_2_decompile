extern ShBlock3BF4 *sd_bp_8009FC84;

/* Save the 0x3BF4-byte block at 0xcbc of the rider */
s32 s_bp_80073420(void *p) {
    *sd_bp_8009FC84 = *(ShBlock3BF4 *)((u8 *)p + 0xcbc);
    return sizeof(ShBlock3BF4);
}
