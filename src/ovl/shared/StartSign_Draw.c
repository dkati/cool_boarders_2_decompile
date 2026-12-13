extern TexCell sd_comb_80099214; /* the picture */
extern s16 sd_comb_8009C50C[11];
extern u32 *Sprite_DrawSlanted();
extern u32 *StartSign_DrawPieces();
extern POLY_FT4 *StartSign_DrawTurned();

#ifdef NON_MATCHING
/* Draw one frame of the sign at the start of a run: it slides in, shakes
   and waits, then breaks into flying pieces (StartSign_DrawPieces) while the
   next one spins in, waits and spins away. `count` points at the frame
   counter: counted on unless `hold`, -1 when it is over. */
u32 *StartSign_Draw(u8 *ot, u32 *p, s32 count, s32 hold) {
    s32 *n = (s32 *)count;
    TexCell cell = sd_comb_80099214;
    s32 t = *n;

    if (t < 0) {
        return p;
    }
    if (t < 5) {
        p = Sprite_DrawSlanted(ot, p, 6, (5 - t) * 0xDF / 5 - 0x3F, -0x2F, &cell);
    } else if (t < 16) {
        p = Sprite_DrawSlanted(ot, p, sd_comb_8009C50C[t - 5], -0x3F, -0x2F, &cell);
    } else if (t < 36) {
        p = Sprite_DrawSlanted(ot, p, 0, -0x3F, -0x2F, &cell);
    } else if (t < 46) {
        t -= 36;
        p = Sprite_DrawSlanted(ot, p, 0, -0x3F, -0x2F, &cell);
        p = (u32 *)StartSign_DrawTurned(ot, p, (t - 10) * 0x300, t << 10);
    } else if (t < 50) {
        t -= 46;
        p = StartSign_DrawPieces(ot, p, t);
        p = (u32 *)StartSign_DrawTurned(ot, p, 0, ((4 - t) << 10) + 0x1800);
    } else if (t < 70) {
        p = StartSign_DrawPieces(ot, p, t - 46);
        p = (u32 *)StartSign_DrawTurned(ot, p, 0, 0x1800);
    } else if (t < 80) {
        t -= 70;
        p = StartSign_DrawPieces(ot, p, t + 24);
        p = (u32 *)StartSign_DrawTurned(ot, p, t * -0x300, (10 - t) * 0x1800 / 10);
    } else {
        *n = -1;
    }
    if (*n >= 0 && hold == 0) {
        ++*n;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, StartSign_Draw);
#endif
