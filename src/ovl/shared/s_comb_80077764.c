extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* One number of the time display: the low `n` digits of v (missing
   leading digits get `pad`: -1 = blank, 0 = zero), drawn from the
   digit-strip sprite starting at texture column u, advancing x. */
static s16 s_comb_80077764_num(u8 *ot, SPRT *s, s32 v, s32 n, s32 pad, s32 u, s16 x, s16 y, s16 adv) {
    s16 dig[3];
    s32 i, old;

    if (v < 0) {
        v = -v;
    }
    i = 0;
    while (v > 0 && i < n) {
        dig[i++] = v % 10;
        v /= 10;
    }
    if (i == 0) {
        dig[i++] = 0;
    }
    while (i < n) {
        dig[i++] = pad;
    }
    s->u0 = u;
    s->x0 = x;
    s->y0 = y;
    for (i = n - 1; i >= 0; i--) {
        if (dig[i] >= 0) {
            old = s->u0;
            s->u0 = old + s->w * dig[i];
            s_comb_80096CF4(ot, s);
            s->u0 = old;
        }
        s->x0 += adv;
    }
    return x + adv * n;
}

/* Race time M'SS"mmm in green at (x, y-4): t is in milliseconds. The two
   separator glyphs sit right after the 9 on the digit strip. */
void s_comb_80077764(u8 *w, s16 x, s32 y, s32 t) {
    SPRT *s = (SPRT *)sd_comb_800A4D10;
    s16 adv = *(s16 *)sd_comb_800A4D18;
    u8 *ot = *(u8 **)(w + 4) + 0xC;
    s32 digits = s->u0;
    s32 marks = digits + s->w * 10;

    y -= 4;
    s->r0 = 0x60;
    s->g0 = 0x80;
    s->b0 = 0x60;
    x = s_comb_80077764_num(ot, s, (u32)t / 60000 % 10, 1, -1, digits, x, y, adv);
    x = s_comb_80077764_num(ot, s, 0, 1, -1, marks, x, y, adv);
    x = s_comb_80077764_num(ot, s, (u32)t / 1000 % 60, 2, 0, digits, x, y, adv);
    x = s_comb_80077764_num(ot, s, 1, 1, -1, marks, x, y, adv);
    s_comb_80077764_num(ot, s, (u32)t % 1000, 3, 0, digits, x, y, adv);
    s->u0 = digits;
    s_comb_80096D78(ot, sd_comb_800A4D14);
    s->r0 = 0x80;
    s->g0 = 0x80;
    s->b0 = 0x80;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80077764);
#endif
