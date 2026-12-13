extern void *g_DigitSprites;
extern void *g_DigitModes;
extern void *g_DigitSizes;
extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* Draw |val| with digit picture s in n places (n < 0: as many as needed).
   Spare places are filled with `val` as a digit, so they stay empty only
   when it is negative. */
static void s_FallNumber(u32 *ot, SPRT *s, s32 n, s32 val, s32 adv) {
    s16 dig[16];
    s32 cnt = n, fill = val, i = 0;
    u8 u;

    if (val < 0) {
        val = -val;
    }
    if (n < 0) {
        cnt = 16;
        fill = -1;
    }
    while (val > 0 && i < cnt) {
        dig[i++] = val % 10;
        val /= 10;
    }
    if (i == 0) {
        dig[i++] = 0;
    }
    while (i < cnt) {
        dig[i++] = fill;
    }
    for (i = cnt - 1; i >= 0; i--) {
        if (dig[i] >= 0) {
            u = s->u0;
            s->u0 = u + s->w * dig[i];
            Draw_AddSprite(ot, s);
            s->u0 = u;
            s->x0 += adv;
        } else if (n >= 0) {
            s->x0 += adv;
        }
    }
}

/* Draw val at (x, y): places / 10 big digits, then places % 10 small ones */
void Hud_DrawFallCount(ShWidget *w, s32 x, s32 y, s32 places, s32 val) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *big = (SPRT *)g_DigitSprites + 7;
    SPRT *sml = (SPRT *)g_DigitSprites + 8;
    s16 *sz = (s16 *)g_DigitSizes; /* {width, height} of each picture */
    s32 adv = sz[14];

    big->x0 = x;
    big->y0 = y;
    s_FallNumber(ot, big, places / 10, val, adv);
    sml->x0 = x + places / 10 * adv;
    sml->y0 = y + (sz[15] - sz[17]);
    s_FallNumber(ot, sml, places % 10, val, sz[16]);
    Draw_AddMode(ot, (DR_MODE *)g_DigitModes + 8);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawFallCount);
#endif
