extern ScoreCell g_SixScoresTotalDigit;
extern ScoreCell g_SixScoresTotalUnit;
extern u8 g_SixScoresTotalColour[4];
extern void *Sprite_DrawTurned();

#ifdef NON_MATCHING
/* A number (up to 6 digits) right-aligned at x, then its unit sign, drawn
   with scaled sprites */
void *SixScores_DrawTotal(u_long *ot, void *p, s32 x, s32 y, s32 val, s32 scale) {
    ScoreCell digit = g_SixScoresTotalDigit;
    ScoreCell sign = g_SixScoresTotalUnit;
    u8 rgba[4];
    s32 n = 0;

    *(u32 *)rgba = *(u32 *)g_SixScoresTotalColour;
    x += (scale * 0x3C) >> 9;
    p = Sprite_DrawTurned(ot, p, &sign, x, y, 0, scale, rgba);
    x -= (sign.w * scale) >> 8;
    for (;;) {
        digit.u = (val % 10) * 12 - 0x80;
        val /= 10;
        p = Sprite_DrawTurned(ot, p, &digit, x, y, 0, scale, rgba);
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
