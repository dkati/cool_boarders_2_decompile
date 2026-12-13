#ifdef NON_MATCHING
extern void func_80015F98();
extern void func_800173C0();

/* Go on after a pause */
void s_comb_80060728(void) {
    func_80015F98();
    if (sd_comb_800A5D5C->pad16 >= 0) {
        func_800173C0();
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80060728);
#endif
