extern TexCell sd_comb_80099248[7]; /* the words */
extern s16 sd_comb_80099290[7][3]; /* how long each comes in, stays, leaves */
extern s32 sd_comb_8009C524; /* word shown now */
extern s32 sd_comb_8009C528; /* its number */
extern void *Draw_TurnedCell(u32 *ot, POLY_FT4 *p, s32 x, s32 y, TexCell *t, s32 scale, s32 ang);
extern u32 *JumpPoints_DrawNumber(u32 *ot, u32 *prim, s32 x, s32 y, s32 val, s32 min);
extern POLY_FT4 *JumpPoints_DrawScaled(u32 *ot, POLY_FT4 *p, s32 val, s32 t);
extern POLY_FT4 *JumpPoints_DrawGrowing(u32 *ot, POLY_FT4 *p, s32 val, s32 t);

#ifdef NON_MATCHING
/* Show what a jump earned: a word for the points and the number below it,
   coming in, waiting and leaving in a way of their own for each word
   (0 = no points, 1..5 = the more the better, 6 = points lost). *cnt is
   the frame, counted on unless `hold`, -1 at the end. Packets go to p;
   returns the next free one. */
u32 *JumpPoints_Draw(u32 *ot, u32 *p, s32 val, s32 *cnt, s32 hold) {
    s32 t = *cnt;
    s32 x = 0, y = -0x28, scale = 0x1000, ang = 0;
    s32 kind, d, word = 1;
    s16 *len;

    if (t < 0) {
        return p;
    }
    if (t == 0) {
        sd_comb_8009C528 = val;
        sd_comb_8009C524 = val < 0      ? 6
                           : val == 0   ? 0
                           : val < 600  ? 1
                           : val < 700  ? 2
                           : val < 800  ? 3
                           : val < 900  ? 4
                                        : 5;
    }
    kind = sd_comb_8009C524;
    val = sd_comb_8009C528;
    len = sd_comb_80099290[kind];
    if (t < len[0]) {
        /* coming in */
        d = len[0] - t;
        switch (kind) {
        case 0:
            scale = t < 5 ? t << 11 : ((8 - t) << 13) / 3 + 0x1000;
            break;
        case 1:
        case 2:
            p = JumpPoints_DrawNumber(ot, p, d * d, -0x20, val, -0x68);
            y = -(d - 4) * (d - 4) - 0x18;
            scale = (t << 12) / len[0];
            break;
        case 3:
        case 4:
            p = (u32 *)JumpPoints_DrawScaled(ot, (POLY_FT4 *)p, val, t);
            scale = (t << 12) / len[0];
            ang = d * 386;
            break;
        case 5:
            p = (u32 *)JumpPoints_DrawGrowing(ot, (POLY_FT4 *)p, val, t);
            y = -(d - 2) * (d - 2) - 0x24;
            scale = d * 0x170 + 0x1000;
            break;
        case 6:
            p = JumpPoints_DrawNumber(ot, p, d * d, -0x20, -val, -0x68);
            y = t * t - (len[0] - 1) * (len[0] - 1) - 0x28;
            break;
        }
        p = Draw_TurnedCell(ot, (POLY_FT4 *)p, x, y, &sd_comb_80099248[kind], scale, ang);
    } else if ((t -= len[0]) < len[1]) {
        /* waiting */
        if (kind == 6 && t < 8) {
            y = (t - 3) * (t - 3) - 0x38;
        }
        p = Draw_TurnedCell(ot, (POLY_FT4 *)p, 0, y, &sd_comb_80099248[kind], 0x1000, 0);
        if (kind != 0) {
            p = JumpPoints_DrawNumber(ot, p, 0, -0x20, kind == 6 ? -val : val, -0x68);
        }
    } else {
        /* leaving */
        t -= len[1];
        if (kind == 6) {
            if (t < len[2]) {
                p = JumpPoints_DrawNumber(ot, p, -t * t, -0x20, -val, -0x68);
            }
            y += t * t;
            word = t < 0x1E;
        } else {
            x = t * t;
            word = t < len[2];
        }
        if (word) {
            p = Draw_TurnedCell(ot, (POLY_FT4 *)p, x, y, &sd_comb_80099248[kind], 0x1000, 0);
            if (kind != 0 && kind != 6) {
                p = JumpPoints_DrawNumber(ot, p, -x, -0x20, val, -0x68);
            }
        } else {
            *cnt = -1;
        }
    }
    if (*cnt >= 0 && hold == 0) {
        ++*cnt;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, JumpPoints_Draw);
#endif
