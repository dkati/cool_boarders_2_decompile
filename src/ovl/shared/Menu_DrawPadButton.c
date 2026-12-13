/* for: main_sel mode_sel */
#ifdef OVL_MODE_SEL
#define SIGN_PX 0x2C0
#define SIGN_CX 0x350
#define SIGN_CY 0x1CB
#define SIGN_U 0xF0
#define SIGN_V 0
#else
#define SIGN_PX 0x200
#define SIGN_CX 0x380
#define SIGN_CY 0x1D2
#define SIGN_U 0xD0
#define SIGN_V 0xC0
#endif
extern s32 GetGraphType();

#ifdef NON_MATCHING
/* The sign of a pad button at (x, y): 0x10 triangle, 0x20 or 0x30 circle, 0x40
   cross, 0x80 square */
void *Menu_DrawPadButton(DrawTable *ot, void *p, s32 x, s32 y, s16 button) {
    SPRT *s = p;
    DR_TPAGE *d = (DR_TPAGE *)(s + 1);
    s32 buf = GsGetActiveBuff();
    s32 n = -1;

    switch (button) {
    case 0x10: n = 0; break;
    case 0x40: n = 1; break;
    case 0x80: n = 2; break;
    case 0x20:
    case 0x30: n = 3; break;
    }
    setlen(s, 4);
    setcode(s, 0x64);
    s->r0 = s->g0 = s->b0 = 0x80;
    if (n >= 0) {
        s->clut = GetClut(SIGN_CX + n * 0x10, SIGN_CY);
        s->u0 = SIGN_U;
        s->v0 = SIGN_V + n * 0x10;
    } else {
        s->clut = GetClut(0, 0);
        s->u0 = s->v0 = 0;
    }
    s->x0 = x - 0xA0;
    s->y0 = y - 0x78;
    s->w = s->h = 0x10;
    addPrim(&ot[buf].org[1], s);
    setlen(d, 1);
    d->code[0] = 0xE1000000 | (GetTPage(0, 0, n < 0 ? 0 : SIGN_PX, n < 0 ? 0 : 0x100)
                               & (GetGraphType() == 1 || GetGraphType() == 2 ? 0x27FF : 0x9FF));
    addPrim(&ot[buf].org[1], d);
    return d + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Menu_DrawPadButton);
#endif
#undef SIGN_PX
#undef SIGN_CX
#undef SIGN_CY
#undef SIGN_U
#undef SIGN_V
