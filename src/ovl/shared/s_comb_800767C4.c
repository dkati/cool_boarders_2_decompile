extern SPRT *sd_comb_800A4D08;    /* the picture set: sprites */
extern DR_MODE *sd_comb_800A4D0C; /* and their draw modes */
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Draw picture 16 at its own place */
void s_comb_800767C4(ShWidget *w) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);

    s_comb_80096CF4(ot, sd_comb_800A4D08 + 16);
    s_comb_80096D78(ot, sd_comb_800A4D0C + 16);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800767C4);
#endif
