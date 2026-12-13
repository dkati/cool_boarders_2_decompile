typedef struct {
    s32 unk0;
    u8 *unk4;
} S_hp_8006A874;
extern s32 Hud_DrawNumber();

#ifdef NON_MATCHING
/* The time left: n / 1000 with 3 digits (at most 999) */
void Hud_DrawLongTimeLeft(S_hp_8006A874 *w, u32 n, s32 x, s32 y) {
    u8 *p = w->unk4 + 0xC;

    n /= 1000;
    if (n >= 1000) {
        n = 999;
    }
    Hud_DrawNumber(p, n, x - 10, y - 0x68, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawLongTimeLeft);
#endif
