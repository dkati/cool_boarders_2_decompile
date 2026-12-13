/* for: bp comb free main_sel mode_sel vs */
extern u16 g_FrameCount; /* frame counter */
extern void *Draw_TexturePage();

#ifdef OVL_MAIN_SEL
#define DIGIT_U 0
#define DIGIT_V 0xB0
#define DIGIT_CLUT 0x747A
#define DIGIT_PAGE 0x1C
#elif defined(OVL_MODE_SEL)
#define DIGIT_U 0x80
#define DIGIT_V 0x40
#define DIGIT_CLUT 0x7434
#define DIGIT_PAGE 8
#else
#define DIGIT_U 0x50
#define DIGIT_V 0x3C
#define DIGIT_CLUT 0x7376
#define DIGIT_PAGE 0x16
#endif

#ifdef NON_MATCHING
/* A race time as 8 digit sprites, right to left: hundredths (2 digits),
   a separator, seconds (base 6 then 10), a separator and minutes (3
   digits). flash: red-white colour cycling. Then the texture page. */
void *Records_DrawTime(u_long *ot, SPRT *p, s32 x, s32 y, s32 t, s32 flash) {
    s32 n, d;
    s32 c;
    s16 px = x + 0x38;

    c = (g_FrameCount + 0x12) % 32;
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
        p->u0 = d * 8 + DIGIT_U;
        p->v0 = DIGIT_V;
        setlen(p, 4);
        p->x0 = px;
        p->y0 = y;
        p->clut = DIGIT_CLUT;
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
    return Draw_TexturePage(ot, (DR_TPAGE *)p, DIGIT_PAGE);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Records_DrawTime);
#endif
#undef DIGIT_U
#undef DIGIT_V
#undef DIGIT_CLUT
#undef DIGIT_PAGE
