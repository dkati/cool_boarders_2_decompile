#ifdef NON_MATCHING
/* Stop it */
void BoardSound_Stop(void) {
    SpuSetKey(0, 0x600000);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardSound_Stop);
#endif
