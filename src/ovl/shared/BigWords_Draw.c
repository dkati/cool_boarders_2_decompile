extern TexCell sd_comb_800992D8[6];
extern TexCell sd_comb_80099314[3];
extern s16 sd_comb_80099334[4]; /* how high each bounce goes (square root) */
extern s16 sd_comb_8009C50C[11];
extern s32 g_BigWordPlace;
extern s16 sd_comb_800A4D58; /* bounces left */
extern s16 sd_comb_800A4D5C; /* top of the bounce, frame */
extern u32 *Sprite_DrawSlanted();
extern POLY_FT4 *BigWords_DrawCell(u32 *ot, POLY_FT4 *p, s32 y, TexCell *d, s32 dy);

#ifdef NON_MATCHING
/* The big messages of a race. `what` = first word (what / 4: 0, 1, or 2 for
   none) and second word (what % 4: 0 = none, 1 = grows as it drops in, for
   13 one of three places; 2 = falls on the first and bounces, 3 = comes
   in from the side). *cnt is the frame, counted on unless `hold`, -1 at
   the end. Packets go to p; returns the next free one. */
u32 *BigWords_Draw(u32 *ot, u32 *p, s32 what, s32 *cnt, s32 hold) {
    s32 first = what / 4;
    TexCell *c = &sd_comb_800992D8[first == 1];
    TexCell *w;
    s32 t = *cnt;
    s32 d, h, q;

    if (t < 0) {
        return p;
    }
    if (t == 0) {
        sd_comb_800A4D58 = 3;
        sd_comb_800A4D5C = sd_comb_80099334[3];
        if (first == 2) {
            t = *cnt = 0x24;
        }
    }
    if (t < 5) {
        p = Sprite_DrawSlanted(ot, p, 6, (5 - t) * 0xDF / 5 - 0x3F, -0x2F, c);
    } else if ((t -= 5) < 11) {
        p = Sprite_DrawSlanted(ot, p, sd_comb_8009C50C[t], -0x3F, -0x2F, c);
    } else if ((t -= 11) < 20) {
        p = Sprite_DrawSlanted(ot, p, 0, -0x3F, -0x2F, c);
    } else {
        t -= 20;
        switch (what % 4) {
        case 0:
            if (t < 5) {
                p = Sprite_DrawSlanted(ot, p, 6, -t * 0xDF / 5 - 0x3F, -0x2F, c);
            } else {
                *cnt = -1;
            }
            break;
        case 1:
            w = what != 13 ? &sd_comb_800992D8[2] : &sd_comb_80099314[g_BigWordPlace];
            if (t < 17) {
                if (t < 5 && first != 2) {
                    p = Sprite_DrawSlanted(ot, p, 6, -t * 0xDF / 5 - 0x3F, -0x2F, c);
                }
                d = 12 - t;
                p = Draw_TurnedCell(ot, (POLY_FT4 *)p, 0, -d * d * 3 / 4 - 5, w, (t << 12) / 17, 0);
            } else if ((t -= 17) < 0xC1) {
                p = Sprite_DrawSlanted(ot, p, 0, what != 13 ? -0x3F : -w->w / 2, -0x2C, w);
            } else {
                *cnt = -1;
            }
            break;
        case 2:
            w = &sd_comb_800992D8[3];
            if (t < 11) {
                q = t * t - 0x64;
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, q - 0x2C, w);
                if (first != 2) {
                    /* squash the first word */
                    p = (u32 *)BigWords_DrawCell(ot, (POLY_FT4 *)p, -0x20, c, q < -0x1F ? -0x1F : q);
                }
            } else if ((t -= 11) < 0x22) {
                d = t - sd_comb_800A4D5C + 1;
                h = sd_comb_80099334[sd_comb_800A4D58];
                q = d * d - h * h;
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, q - 0x2C, w);
                if (first < 2) {
                    p = (u32 *)BigWords_DrawCell(ot, (POLY_FT4 *)p, -0x20, c, q < -0x1F ? -0x1F : q);
                }
                if (q >= 0) {
                    sd_comb_800A4D58--;
                    sd_comb_800A4D5C = sd_comb_80099334[sd_comb_800A4D58] + t;
                }
            } else if ((t -= 0x22) < 0xA5) {
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, -0x2C, w);
            } else {
                *cnt = -1;
            }
            break;
        case 3:
            w = &sd_comb_800992D8[4];
            if (t < 5) {
                p = Sprite_DrawSlanted(ot, p, 6, (5 - t) * 0xDF / 5 - 0x3F, -0x2C, w);
                if (first != 2) {
                    p = Sprite_DrawSlanted(ot, p, 6, -t * 0xDF / 5 - 0x3F, -0x2F, c);
                }
            } else if ((t -= 5) < 11) {
                p = Sprite_DrawSlanted(ot, p, sd_comb_8009C50C[t], -0x3F, -0x2C, w);
                if (first != 2) {
                    p = Sprite_DrawSlanted(ot, p, 6, -(t + 5) * 0xDF / 5 - 0x3F, -0x2F, c);
                }
            } else if ((t -= 11) < 0xC2) {
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, -0x2C, w);
            } else {
                *cnt = -1;
            }
            break;
        default:
            *cnt = -1;
            break;
        }
    }
    if (*cnt >= 0 && hold == 0) {
        ++*cnt;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigWords_Draw);
#endif
