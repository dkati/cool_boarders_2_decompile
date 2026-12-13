#ifdef NON_MATCHING
extern s32 func_80016A24();

/* The speaker says phrase `id` (-1 = nothing); nobody speaks in BP */
void s_comb_80069D40(s32 id) {
#ifndef OVL_BP
    if (id >= 0) {
        func_80016A24(0x20000, id);
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80069D40);
#endif
