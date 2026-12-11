extern s32 s_mode_sel_8006F524();
extern u32 s_mode_sel_8006F5BC();

#ifdef NON_MATCHING
/* Wait for the MDEC output (mode 0) or return its busy bit */
s32 s_mode_sel_8006F1E8(s32 mode) {
    if (mode == 0) {
        return s_mode_sel_8006F524();
    }
    return (s_mode_sel_8006F5BC() >> 24) & 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F1E8);
#endif
