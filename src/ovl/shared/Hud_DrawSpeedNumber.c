extern void Draw_AddSprite();
extern void Draw_AddMode();

#ifdef NON_MATCHING
/* A 3-digit number in red with the digit sprite. Returns the places drawn. */
s32 Hud_DrawSpeedNumber(u32 *ot, s32 n, s32 x, s32 y) {
    s16 step = *(s16 *)g_DigitSizes;
    ShFont *s;
    s16 d[3];
    s32 cnt;
    s32 i;
    u8 u;

    ((ShFont *)g_DigitSprites)->r = 0x80;
    ((ShFont *)g_DigitSprites)->g = 0x40;
    ((ShFont *)g_DigitSprites)->b = 0x40;
    s = g_DigitSprites;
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
            Draw_AddSprite(ot, s);
            cnt++;
            s->u = u;
            s->x += step;
        } else {
            cnt++;
            s->x += step;
        }
    }
    Draw_AddMode(ot, g_DigitModes);
    ((ShFont *)g_DigitSprites)->r = 0x80;
    ((ShFont *)g_DigitSprites)->g = 0x80;
    ((ShFont *)g_DigitSprites)->b = 0x80;
    return cnt;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawSpeedNumber);
#endif
