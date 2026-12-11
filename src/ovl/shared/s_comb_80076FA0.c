extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Number n with the digit sprite, right-aligned in width digits ending at
   x (width < 0: up to 16 digits, no blanks). Returns the digits drawn. */
s32 s_comb_80076FA0(u32 *ot, s32 n, s32 x, s32 y, s32 width) {
    s16 d[16];
    s16 step = ((DVECTOR *)sd_comb_800A4D18)[1].vx;
    ShColor *s = (ShColor *)((SPRT *)sd_comb_800A4D10 + 1);
    s32 blanks;
    s32 cnt;
    s32 i;
    u8 u;

    if (n < 0) {
        n = -n;
    }
    blanks = width;
    if (width < 0) {
        blanks = -1;
        width = 16;
    }
    i = 0;
    while (n > 0 && i < width) {
        d[i++] = n % 10;
        n /= 10;
    }
    if (i == 0) {
        i = 1;
        d[0] = 0;
    }
    for (; i < width; i++) {
        d[i] = -1;
    }
    cnt = 0;
    s->x = x - 0x18;
    s->y = y;
    for (i = width - 1; i >= 0; i--) {
        if (d[i] >= 0) {
            u = s->u;
            s->u = u + s->unk10 * d[i];
            s_comb_80096CF4(ot, s);
            cnt++;
            s->u = u;
            s->x += step;
        } else if (blanks >= 0) {
            cnt++;
            s->x += step;
        }
    }
    s_comb_80096D78(ot, (DR_MODE *)sd_comb_800A4D14 + 1);
    return cnt;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80076FA0);
#endif
