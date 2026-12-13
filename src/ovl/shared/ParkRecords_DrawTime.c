/* for: mode_sel tm */
#ifdef OVL_MODE_SEL
#define TIME_U 0x80
#define TIME_V 0x40
#define TIME_CLUT 0x7434
#define TIME_PAGE 8
#else
#define TIME_U 0x50
#define TIME_V 0x3C
#define TIME_CLUT 0x7376
#define TIME_PAGE 0x16
#endif
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* A time with two decimals, minutes and seconds, written from right to left;
   10 and 11 are the two marks between the numbers */
void *ParkRecords_DrawTime(u_long *ot, void *p, s32 x, s32 y, s32 t) {
    SPRT *s;
    s32 i, d;

    x += 0x38;
    for (i = 7; i >= -2 && (i >= 0 || t != 0); i--) {
        if (i == 2) {
            d = t % 6;
            t /= 6;
        } else if (i == 1) {
            d = 10;
        } else if (i == 4) {
            d = 11;
        } else {
            d = t % 10;
            t /= 10;
        }
        s = p;
        setlen(s, 4);
        setcode(s, 0x64);
        s->x0 = x;
        s->y0 = y;
        s->w = 8;
        s->h = 0x10;
        s->u0 = d * 8 + TIME_U;
        s->v0 = TIME_V;
        s->clut = TIME_CLUT;
        s->r0 = s->g0 = s->b0 = 0x80;
        addPrim(ot, s);
        p = s + 1;
        x -= 8;
    }
    return Draw_TexturePage(ot, p, TIME_PAGE);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ParkRecords_DrawTime);
#endif
#undef TIME_U
#undef TIME_V
#undef TIME_CLUT
#undef TIME_PAGE
