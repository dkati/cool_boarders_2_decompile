/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern u8 sd_bp_8009EBDC[]; /* pad buffers, 0x24 bytes each */
extern u32 func_8001B320();
extern s32 sd_comb_800A4CB8;
extern s32 sd_comb_800A5EAC;
extern s32 sd_comb_800A5EB0;

#ifdef NON_MATCHING
/* Read both pads: buttons of pad 1 low, pad 2 high (also returned) */
u32 s_comb_80075A68(void) {
    u32 p1 = func_8001B320(0, sd_bp_8009EBDC);
    u32 p2 = func_8001B320(1, sd_bp_8009EBDC + 0x24);

    if (p1 & 0xFFFF0000) {
        sd_comb_800A5EAC = -1;
    } else {
        sd_comb_800A5EAC = 0;
    }
    sd_comb_800A5EB0 = 0;
    sd_comb_800A4CB8 = (p1 & 0xFFFF) | (p2 << 16);
    return sd_comb_800A4CB8;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80075A68);
#endif
