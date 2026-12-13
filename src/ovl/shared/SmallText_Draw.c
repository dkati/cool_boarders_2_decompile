/* for: ending tm */
#ifdef OVL_ENDING
#define SMALL_CX 0x300
#define SMALL_CY 0x1CE
#define SMALL_U 0x80
#define SMALL_PX 0x1C0
#else
#define SMALL_CX 0x3E0
#define SMALL_CY 0x1CC
#define SMALL_U 0
#define SMALL_PX 0x140
#endif
extern s32 GetGraphType();
extern int strlen();

#ifdef NON_MATCHING
/* Write text in the small letters (8 x 12, from the space on, 16 per line) at
   (x, y) from the top left of the screen */
void *SmallText_Draw(u_long *ot, void *p, char *text, u16 x, u16 y) {
    s16 n = strlen(text);
    SPRT *s = p;
    DR_TPAGE *d;
    s32 i, c;

    for (i = 0; i < n; i++) {
        c = (u8)text[i] - 0x20;
        if (c != 0) {
            setlen(s, 4);
            setcode(s, 0x64);
            s->r0 = s->g0 = s->b0 = 0x80;
            s->clut = GetClut(SMALL_CX, SMALL_CY);
            s->u0 = c % 16 * 8 + SMALL_U;
            s->v0 = c / 16 * 12;
            s->x0 = x - 0xA0 + i * 8;
            s->y0 = y - 0x78;
            s->w = 8;
            s->h = 12;
            addPrim(ot, s);
            s++;
        }
    }
    d = (DR_TPAGE *)s;
    setlen(d, 1);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        d->code[0] = 0xE1001000 | (GetTPage(0, 0, SMALL_PX, 0x100) & 0x27FF);
    } else {
        d->code[0] = 0xE1000400 | (GetTPage(0, 0, SMALL_PX, 0x100) & 0x9FF);
    }
    addPrim(ot, d);
    return d + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, SmallText_Draw);
#endif
#undef SMALL_CX
#undef SMALL_CY
#undef SMALL_U
#undef SMALL_PX
