extern TexCell g_BigWords[6];
extern TexCell g_BigPlaceWords[3];
extern s16 g_BigWordBounces[4]; /* how high each bounce goes (square root) */
extern s16 g_WordSlantSteps[11];
extern s32 g_BigWordPlace;
extern s16 g_BigWordBouncesLeft;
extern s16 g_BigWordBounceTop; /* top of the bounce, frame */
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
    TexCell *c = &g_BigWords[first == 1];
    TexCell *w;
    s32 t = *cnt;
    s32 d, h, q;

    if (t < 0) {
        return p;
    }
    if (t == 0) {
        g_BigWordBouncesLeft = 3;
        g_BigWordBounceTop = g_BigWordBounces[3];
        if (first == 2) {
            t = *cnt = 0x24;
        }
    }
    if (t < 5) {
        p = Sprite_DrawSlanted(ot, p, 6, (5 - t) * 0xDF / 5 - 0x3F, -0x2F, c);
    } else if ((t -= 5) < 11) {
        p = Sprite_DrawSlanted(ot, p, g_WordSlantSteps[t], -0x3F, -0x2F, c);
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
            w = what != 13 ? &g_BigWords[2] : &g_BigPlaceWords[g_BigWordPlace];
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
            w = &g_BigWords[3];
            if (t < 11) {
                q = t * t - 0x64;
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, q - 0x2C, w);
                if (first != 2) {
                    /* squash the first word */
                    p = (u32 *)BigWords_DrawCell(ot, (POLY_FT4 *)p, -0x20, c, q < -0x1F ? -0x1F : q);
                }
            } else if ((t -= 11) < 0x22) {
                d = t - g_BigWordBounceTop + 1;
                h = g_BigWordBounces[g_BigWordBouncesLeft];
                q = d * d - h * h;
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, q - 0x2C, w);
                if (first < 2) {
                    p = (u32 *)BigWords_DrawCell(ot, (POLY_FT4 *)p, -0x20, c, q < -0x1F ? -0x1F : q);
                }
                if (q >= 0) {
                    g_BigWordBouncesLeft--;
                    g_BigWordBounceTop = g_BigWordBounces[g_BigWordBouncesLeft] + t;
                }
            } else if ((t -= 0x22) < 0xA5) {
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, -0x2C, w);
            } else {
                *cnt = -1;
            }
            break;
        case 3:
            w = &g_BigWords[4];
            if (t < 5) {
                p = Sprite_DrawSlanted(ot, p, 6, (5 - t) * 0xDF / 5 - 0x3F, -0x2C, w);
                if (first != 2) {
                    p = Sprite_DrawSlanted(ot, p, 6, -t * 0xDF / 5 - 0x3F, -0x2F, c);
                }
            } else if ((t -= 5) < 11) {
                p = Sprite_DrawSlanted(ot, p, g_WordSlantSteps[t], -0x3F, -0x2C, w);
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
