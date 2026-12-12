extern SPRT *sd_comb_800A4D08;    /* the picture set: sprites */
extern DR_MODE *sd_comb_800A4D0C; /* and their draw modes */
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Draw picture 2 with its middle at x */
void s_comb_80076310(ShWidget *w, s32 x) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = sd_comb_800A4D08 + 2;

    s->x0 = x - (s16)s->w / 2;
    s_comb_80096CF4(ot, s);
    s_comb_80096D78(ot, sd_comb_800A4D0C + 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80076310);
#endif
