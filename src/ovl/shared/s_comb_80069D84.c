#ifdef NON_MATCHING
extern s32 func_80016A24();
#if defined(OVL_VS)
#define CRY_FIRST 0xF
#define CRY_OTHER(who) ((who) == 5 ? 0x40 : 0x42)
#elif defined(OVL_HP)
#define CRY_FIRST 0x31
#define CRY_OTHER(who) 0x2F
#elif defined(OVL_COMB)
#define CRY_FIRST 0x1D
#define CRY_OTHER(who) 0x1C
#else
#define CRY_FIRST 0x1D
#define CRY_OTHER(who) 0x1A
#endif

/* The rider `who` cries out; riders 5 and 6 have two cries of their own */
void s_comb_80069D84(s32 id, s32 who) {
    if (id < 0) {
        return;
    }
    if (who == 5 || who == 6) {
        id = CRY_OTHER(who) + (id >= CRY_FIRST && id < CRY_FIRST + 5 ? 0 : 1);
    }
#ifdef OVL_VS
    else {
        id += who * 10;
    }
#endif
    func_80016A24(0x10000, id);
}
#undef CRY_FIRST
#undef CRY_OTHER
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80069D84);
#endif
