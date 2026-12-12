/* for: bp omt sbc1 sbc2 tm */
extern ShBlock3BF4 *sd_bp_8009FC84;

/* Restore the 0x3BF4-byte block at RO(0xCC4) of the rider */
s32 s_bp_80073470(void *p) {
    *(ShBlock3BF4 *)((u8 *)p + RO(0xCC4)) = *sd_bp_8009FC84;
    return sizeof(ShBlock3BF4);
}
