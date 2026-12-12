extern SPRT *sd_comb_800A4D08;    /* the picture set: sprites */
extern DR_MODE *sd_comb_800A4D0C; /* and their draw modes */
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Draw picture 0 at (x, y); ot = the list itself, not a widget */
void s_comb_800762C4(u32 *ot, s32 x, s32 y) {
    SPRT *s = sd_comb_800A4D08;

    s->x0 = x;
    s->y0 = y;
    s_comb_80096CF4(ot, s);
    s_comb_80096D78(ot, sd_comb_800A4D0C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800762C4);
#endif
