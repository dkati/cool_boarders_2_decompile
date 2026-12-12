extern SPRT *sd_comb_800A4D08;    /* the picture set: sprites */
extern DR_MODE *sd_comb_800A4D0C; /* and their draw modes */
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Draw picture 13 at (x, y) */
void s_comb_8007676C(ShWidget *w, s32 x, s32 y) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = sd_comb_800A4D08 + 13;

    s->x0 = x;
    s->y0 = y;
    s_comb_80096CF4(ot, s);
    s_comb_80096D78(ot, sd_comb_800A4D0C + 13);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007676C);
#endif
