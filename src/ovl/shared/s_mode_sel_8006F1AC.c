extern s32 s_mode_sel_8006F48C();
extern u32 s_mode_sel_8006F5BC();

#ifdef NON_MATCHING
/* Wait for the MDEC input (mode 0) or return its busy bit */
s32 s_mode_sel_8006F1AC(s32 mode) {
    if (mode == 0) {
        return s_mode_sel_8006F48C();
    }
    return (s_mode_sel_8006F5BC() >> 29) & 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006F1AC);
#endif
