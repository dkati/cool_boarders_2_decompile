extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Number n with the digit sprite, right-aligned in width digits ending at
   x (width < 0: up to 16 digits, no blanks). Returns the digits drawn. */
s32 Hud_DrawNumber(u32 *ot, s32 n, s32 x, s32 y, s32 width) {
    s16 d[16];
    s16 step = ((DVECTOR *)g_DigitSizes)[1].vx;
    ShFont *s = (ShFont *)((SPRT *)g_DigitSprites + 1);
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
            Draw_AddSprite(ot, s);
            cnt++;
            s->u = u;
            s->x += step;
        } else if (blanks >= 0) {
            cnt++;
            s->x += step;
        }
    }
    Draw_AddMode(ot, (DR_MODE *)g_DigitModes + 1);
    return cnt;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawNumber);
#endif
