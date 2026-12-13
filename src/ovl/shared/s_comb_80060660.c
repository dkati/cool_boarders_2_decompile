extern s32 sd_comb_8009FF90;
extern s32 s_comb_8008DB08();

#ifdef NON_MATCHING
/* Result of the run: 2, 1 or 0 */
s32 s_comb_80060660(u8 *p) {
    s32 r;
    s32 *q = &sd_comb_8009FF90;
    s32 f = g_Race->mode != 3;

    *(s16 *)(p + 0xCD2) = *(s32 *)(p + 0xCBC);
    r = s_comb_8008DB08(g_Race->course, q, f);
    g_Race->unk1C = *q;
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
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80060660);
#endif
