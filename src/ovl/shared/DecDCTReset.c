extern void MDEC_reset();

/* MDEC reset (mode 0 also resets the callbacks) */
void DecDCTReset(s32 mode) {
    if (mode == 0) {
        ResetCallback();
    }
    MDEC_reset(mode);
}
