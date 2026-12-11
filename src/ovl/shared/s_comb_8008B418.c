extern u16 D_80047DC0; /* frame counter */
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* A race time as 8 digit sprites, right to left: hundredths (2 digits),
   a separator, seconds (base 6 then 10), a separator and minutes (3
   digits). flash: red-white colour cycling. Then the texture page. */
void *s_comb_8008B418(u_long *ot, SPRT *p, s32 x, s32 y, s32 t, s32 flash) {
    s32 n, d;
    s32 c;
    s16 px = x + 0x38;

    c = (D_80047DC0 + 0x12) % 32;
    for (n = 7; n >= 0; n--) {
        if (n == 2) {
            d = t % 6;
            t /= 6;
        } else if (n == 1) {
            d = 10;
        } else if (n == 4) {
            d = 11;
        } else {
            d = t % 10;
            t /= 10;
        }
        p->code = 0x64;
        p->w = 8;
        p->h = 0x10;
        p->u0 = d * 8 + 0x50;
        p->v0 = 0x3C;
        setlen(p, 4);
        p->x0 = px;
        p->y0 = y;
        p->clut = 0x7376;
        if (flash) {
            p->r0 = 0xC0;
            p->g0 = p->b0 = -0x40 - c * 0x90 / 32;
            c = (c + 2) % 32;
        } else {
            p->r0 = p->g0 = p->b0 = 0x80;
        }
        px -= 8;
        addPrim(ot, p);
        p++;
    }
    return func_80012B6C(ot, (DR_TPAGE *)p, 0x16);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8008B418);
#endif
