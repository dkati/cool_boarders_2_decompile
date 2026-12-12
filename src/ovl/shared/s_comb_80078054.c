extern void *sd_comb_800A4D10;
extern void *sd_comb_800A4D14;
extern void *sd_comb_800A4D18;
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Draw val with digit picture s, right aligned in n places */
static void s_comb_80078054_num(u32 *ot, SPRT *s, s32 x, s32 y, s32 n, s32 val, s32 adv) {
    s16 dig[6];
    s32 i = 0;
    u8 u;

    if (val < 0) {
        val = -val;
    }
    do {
        dig[i++] = val % 10;
        val /= 10;
    } while (val > 0 && i < n);
    while (i < n) {
        dig[i++] = -1;
    }
    s->x0 = x;
    s->y0 = y;
    for (i = n - 1; i >= 0; i--) {
        if (dig[i] >= 0) {
            u = s->u0;
            s->u0 = u + s->w * dig[i];
            s_comb_80096CF4(ot, s);
            s->u0 = u;
        }
        s->x0 += adv;
    }
}

/* Draw a score at (x, y): 6 digits, then the two unit pictures (cells 0
   and 1 of the next sprite); `mode` also sends their draw mode */
void s_comb_80078054(ShWidget *w, s32 x, s32 y, s32 val, s32 mode) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = (SPRT *)sd_comb_800A4D10;
    s32 adv = ((s16 *)sd_comb_800A4D18)[10];

    s_comb_80078054_num(ot, s + 5, x, y, 6, val, adv);
    s_comb_80078054_num(ot, s + 6, x + adv * 6, y, 1, 0, adv);
    s_comb_80078054_num(ot, s + 6, x + adv * 7, y, 1, 1, adv);
    if (mode != 0) {
        s_comb_80096D78(ot, (DR_MODE *)sd_comb_800A4D14 + 5);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80078054);
#endif
