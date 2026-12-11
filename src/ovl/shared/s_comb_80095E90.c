extern void s_comb_80095D20();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
void s_comb_80095E90(u32 *ot, s32 i, s32 a2, s32 a3, s32 a4, s32 a5) {
    s_comb_80095D20(ot, &sd_comb_800A5B38[i], a2, a3, a4,
                    sd_comb_800A5B38[i].unk20, sd_comb_800A5B38[i].unk22, a5);
    s_comb_80096D78(ot, &sd_comb_800A5B38[i].prim);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80095E90);
#endif
