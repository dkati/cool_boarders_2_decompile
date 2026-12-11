extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* A 3-digit number in red with the digit sprite. Returns the places drawn. */
s32 s_comb_8007715C(u32 *ot, s32 n, s32 x, s32 y) {
    s16 step = *(s16 *)sd_comb_800A4D18;
    ShColor *s;
    s16 d[3];
    s32 cnt;
    s32 i;
    u8 u;

    ((ShColor *)sd_comb_800A4D10)->r = 0x80;
    ((ShColor *)sd_comb_800A4D10)->g = 0x40;
    ((ShColor *)sd_comb_800A4D10)->b = 0x40;
    s = sd_comb_800A4D10;
    if (n < 0) {
        n = -n;
    }
    i = 0;
    while (n > 0 && i < 3) {
        d[i++] = n % 10;
        n /= 10;
    }
    if (i == 0) {
        i = 1;
        d[0] = 0;
    }
    for (; i < 3; i++) {
        d[i] = -1;
    }
    cnt = 0;
    s->x = x;
    s->y = y;
    for (i = 2; i >= 0; i--) {
        if (d[i] >= 0) {
            u = s->u;
            s->u = u + s->unk10 * d[i];
            s_comb_80096CF4(ot, s);
            cnt++;
            s->u = u;
            s->x += step;
        } else {
            cnt++;
            s->x += step;
        }
    }
    s_comb_80096D78(ot, sd_comb_800A4D14);
    ((ShColor *)sd_comb_800A4D10)->r = 0x80;
    ((ShColor *)sd_comb_800A4D10)->g = 0x80;
    ((ShColor *)sd_comb_800A4D10)->b = 0x80;
    return cnt;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007715C);
#endif
