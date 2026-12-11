extern void s_comb_80096CF4();
extern void s_comb_80095C84();

#ifdef NON_MATCHING
/* Number n in the current text colour, right-aligned in width digits from
   (x, y); empty places get fill (width < 0: up to 16, none).
   Returns the places drawn. */
s32 s_comb_8007735C(u32 *ot, s32 n, s32 x, s32 y, s32 width, s32 fill) {
    ShColor *c = &sd_comb_800A5B38[sd_comb_800A5D28];
    u8 v = c->v;
    s16 step = c->unk20;
    s16 d[16];
    s32 blanks;
    s32 cnt;
    s32 i;
    u8 u;

    c->v = v + c->unk12;
    if (n < 0) {
        n = -n;
    }
    blanks = width;
    if (width < 0) {
        blanks = -1;
        width = 16;
        fill = -1;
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
        d[i] = fill;
    }
    cnt = 0;
    c->x = x;
    c->y = y;
    for (i = width - 1; i >= 0; i--) {
        if (d[i] >= 0) {
            u = c->u;
            c->u = u + c->unk10 * d[i];
            s_comb_80096CF4(ot, c);
            cnt++;
            c->u = u;
            c->x += step;
        } else if (blanks >= 0) {
            cnt++;
            c->x += step;
        }
    }
    s_comb_80095C84(ot, sd_comb_800A5D28);
    c->v = v;
    return cnt;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007735C);
#endif
