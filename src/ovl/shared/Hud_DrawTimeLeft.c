extern s32 Hud_DrawNumber();

#ifdef NON_MATCHING
/* The time left: n / 1000 with 2 digits (at most 99) */
void Hud_DrawTimeLeft(DrawTable *w, u32 n, s32 x, s32 y) {
    u8 *p = (u8 *)(w->org + 3);

    n /= 1000;
    if (n >= 100) {
        n = 99;
    }
    Hud_DrawNumber(p, n, x, y - 0x68, 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawTimeLeft);
#endif
