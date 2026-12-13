extern s32 MDEC_out_sync();
extern u32 MDEC_status();

#ifdef NON_MATCHING
/* Wait for the MDEC output (mode 0) or return its busy bit */
s32 DecDCToutSync(s32 mode) {
    if (mode == 0) {
        return MDEC_out_sync();
    }
    return (MDEC_status() >> 24) & 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, DecDCToutSync);
#endif
