extern s32 Hud_DrawNumber();

#ifdef NON_MATCHING
/* The time left: n / 1000 with 3 digits (at most 999) */
void Hud_DrawLongTimeLeft(DrawTable *w, u32 n, s32 x, s32 y) {
    u8 *p = (u8 *)(w->org + 3);

    n /= 1000;
    if (n >= 1000) {
        n = 999;
    }
    Hud_DrawNumber(p, n, x - 10, y - 0x68, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawLongTimeLeft);
#endif
