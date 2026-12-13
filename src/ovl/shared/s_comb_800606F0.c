#ifdef NON_MATCHING
extern void func_80015F68();
extern void func_800172B8();

/* Pause: the music and the voices of the race stop */
void s_comb_800606F0(void) {
    func_80015F68();
    func_800172B8();
    SpuSetKey(0, 0x780FF);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800606F0);
#endif
