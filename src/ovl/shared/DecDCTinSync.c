extern s32 MDEC_in_sync();
extern u32 MDEC_status();

#ifdef NON_MATCHING
/* Wait for the MDEC input (mode 0) or return its busy bit */
s32 DecDCTinSync(s32 mode) {
    if (mode == 0) {
        return MDEC_in_sync();
    }
    return (MDEC_status() >> 29) & 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, DecDCTinSync);
#endif
