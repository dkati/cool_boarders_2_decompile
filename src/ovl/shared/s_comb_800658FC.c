#ifdef NON_MATCHING
extern void func_80015FC8();
extern void func_80016010();
extern s16 func_80016220();

/* Load effects and voices, and wait until they are there */
void s_comb_800658FC(s32 effects, s32 voices) {
    func_80015FC8();
    VSync(3);
    func_80016010(effects, voices, -1);
    while (func_80016220() != 0) {
        VSync(0);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800658FC);
#endif
