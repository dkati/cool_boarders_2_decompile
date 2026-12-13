#ifdef NON_MATCHING
/* An effect on voice 20 that fades in and out */
extern s32 sd_comb_8009C57C; /* pictures to fade in, -1 = not now */
extern s32 sd_comb_8009C580; /* pictures to fade out, -1 = not now */
extern s16 sd_comb_8009C584; /* its full volume */
extern s32 sd_comb_800A4D78; /* pictures since the fade began */
extern void func_80015C8C();

void s_comb_8007E6D4(s32 id, s32 fade, s32 vol) {
    sd_comb_8009C57C = fade;
    sd_comb_8009C584 = vol;
    sd_comb_8009C580 = -1;
    sd_comb_800A4D78 = 0;
    func_80015C8C(0x5CE, 0x100000, id, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E6D4);
#endif
