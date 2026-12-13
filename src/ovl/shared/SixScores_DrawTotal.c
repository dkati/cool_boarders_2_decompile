typedef struct {
    u8 u, v;
    u16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} S80085D54_T; /* TexCell */
extern S80085D54_T g_SixScoresTotalDigit;
extern S80085D54_T g_SixScoresTotalUnit;
extern u8 g_SixScoresTotalColour[4];
extern void *Sprite_DrawTurned();

#ifdef NON_MATCHING
/* A number (up to 6 digits) right-aligned at x, then its unit sign, drawn
   with scaled sprites */
s32 SixScores_DrawTotal(s32 ot, s32 p, s32 x, s32 y, s32 val, s32 scale) {
    S80085D54_T digit = g_SixScoresTotalDigit;
    S80085D54_T sign = g_SixScoresTotalUnit;
    u8 rgba[4];
    s32 n = 0;

    *(u32 *)rgba = *(u32 *)g_SixScoresTotalColour;
    x += (scale * 0x3C) >> 9;
    p = (s32)Sprite_DrawTurned(ot, p, &sign, x, y, 0, scale, rgba);
    x -= (sign.w * scale) >> 8;
    for (;;) {
        digit.u = (val % 10) * 12 - 0x80;
        val /= 10;
        p = (s32)Sprite_DrawTurned(ot, p, &digit, x, y, 0, scale, rgba);
        if (val == 0 || ++n >= 5) {
            break;
        }
        x -= (digit.w * scale) >> 8;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, SixScores_DrawTotal);
#endif
