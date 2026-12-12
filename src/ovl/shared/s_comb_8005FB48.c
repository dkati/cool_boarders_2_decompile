/* for: comb free sbc2 */
extern s32 s_comb_8006A9EC();

#ifdef NON_MATCHING
void s_comb_8005FB48(s32 mode, s32 a1) {
    u8 *p;
    s32 v;
    s32 i;
    s32 z = 0;
    ShGsOT **ot = sd_comb_800A5D0C;

    for (i = 0; i < RIDERS; i++) {
        p = sd_comb_800A5B10[i];
        v = 0;
        if (i == 0 && mode == 2) {
            v = a1 & -(**(s16 **)(p + 0x6D8) != 3);
        }
        *(s32 *)(p + 0x1E0) = s_comb_8006A9EC(*ot, p, v, z, z);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005FB48);
#endif
