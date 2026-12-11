extern s32 sd_comb_8009FF90;
extern s32 sd_comb_8009FF94;
extern s32 s_comb_8008DB08();

#ifdef NON_MATCHING
/* Result of the run: 2, 1 or 0 */
s32 s_comb_800605A8(void) {
    s32 r;
    s32 *q = &sd_comb_8009FF90;
    s32 f = sd_comb_800A5D5C->unk18 != 3;

    if (*(s16 *)(sd_comb_800A5B10[0] + 0x491C) == *(s16 *)(sd_comb_800A5B10[1] + 0x491C)) {
        sd_comb_8009FF94 = -1;
    }
    r = s_comb_8008DB08(sd_comb_800A5D5C->unk14, q, f);
    sd_comb_800A5D5C->unk1C = *q;
    if (r != 1) {
        if (r < 2) {
            if (r == 0) {
                r = 2;
            } else {
                r = 0;
            }
        } else {
            r = 0;
        }
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800605A8);
#endif
