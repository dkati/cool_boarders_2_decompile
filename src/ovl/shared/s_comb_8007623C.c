extern SPRT *sd_comb_800A4D08;    /* the picture set: sprites */
extern DR_MODE *sd_comb_800A4D0C; /* and their draw modes */
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Draw picture 1 moved by (x, y) from its own place */
void s_comb_8007623C(ShWidget *w, s32 x, s32 y) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = sd_comb_800A4D08 + 1;
    s16 x0 = s->x0, y0 = s->y0;

    s->x0 = x0 + x;
    s->y0 = y0 + y;
    s_comb_80096CF4(ot, s);
    s_comb_80096D78(ot, sd_comb_800A4D0C + 1);
    s->x0 = x0;
    s->y0 = y0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007623C);
#endif
