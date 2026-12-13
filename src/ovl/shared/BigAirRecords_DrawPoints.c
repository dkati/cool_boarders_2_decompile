/* for: main_sel mode_sel */
#if defined(OVL_MAIN_SEL)
#define PLATE_PAGE 0x1E
#define DIG_U 0
#define DIG_V 0xB0
#define DIG_CLUT 0x73FA
#define DIG_PAGE 0x1C
#elif defined(OVL_MODE_SEL)
#define PLATE_PAGE 8
#define DIG_U 0x80
#define DIG_V 0x40
#define DIG_CLUT 0x733E
#define DIG_PAGE 8
#else
#define PLATE_PAGE 0x17
#define DIG_U 0x50
#define DIG_V 0x3C
#define DIG_CLUT 0x733E
#define DIG_PAGE 0x16
#endif
extern u16 g_FrameCount;
extern TexCell sd_main_sel_8007AAFC;
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* A score with the "pts" mark behind it, written from right to left; hot lets the colours run through it (blue == 1: green
   stays, else blue stays) */
void *BigAirRecords_DrawPoints(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue) {
    TexCell mark = sd_main_sel_8007AAFC;
    s32 ph = (g_FrameCount + 0x14) % 32;
    SPRT *s;
    s32 i;

    x += 0x38;
    for (i = 2; i >= 0; i--) {
        x -= 8;
        s = p;
        setlen(s, 4);
        setcode(s, 0x64);
        s->w = 8;
        s->h = 0x10;
        s->x0 = x;
        s->y0 = y;
        s->u0 = mark.u + i * 8;
        s->v0 = mark.v;
        if (hot) {
            if (blue == 1) {
                s->r0 = s->b0 = 0xC0 - ph * 5;
                s->g0 = 0xC0;
            } else {
                s->r0 = s->g0 = 0xC0 - ph * 0x90 / 32;
                s->b0 = 0xC0;
            }
            ph = (ph + 2) % 32;
        } else {
            s->r0 = s->g0 = s->b0 = 0x80;
        }
        s->clut = mark.clut;
        addPrim(ot, s);
        p = s + 1;
    }
    p = Draw_TexturePage(ot, p, PLATE_PAGE);
    x -= 2;
    do {
        x -= 8;
        s = p;
        setlen(s, 4);
        setcode(s, 0x64);
        s->w = 8;
        s->h = 0x10;
        s->x0 = x;
        s->y0 = y;
        s->u0 = v % 10 * 8 + DIG_U;
        s->v0 = DIG_V;
        v /= 10;
        if (hot) {
            if (blue == 1) {
                s->r0 = s->b0 = 0xC0 - ph * 5;
                s->g0 = 0xC0;
            } else {
                s->r0 = s->g0 = 0xC0 - ph * 0x90 / 32;
                s->b0 = 0xC0;
            }
            ph = (ph + 2) % 32;
        } else {
            s->r0 = s->g0 = s->b0 = 0x80;
        }
        s->clut = DIG_CLUT;
        addPrim(ot, s);
        p = s + 1;
    } while (v != 0);
    return Draw_TexturePage(ot, p, DIG_PAGE);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigAirRecords_DrawPoints);
#endif
#undef PLATE_PAGE
#undef DIG_U
#undef DIG_V
#undef DIG_CLUT
#undef DIG_PAGE
