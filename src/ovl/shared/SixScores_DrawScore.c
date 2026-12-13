typedef struct {
    u8 u, v;
    u16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} S80085AB4_C; /* TexCell */
typedef struct {
    u8 digit[4];
    u8 sign[4];
} S80085AB4_K;
extern S80085AB4_C sd_omt_800933F8; /* digit cell */
extern S80085AB4_C sd_omt_80093404; /* unit sign */
extern S80085AB4_K sd_omt_80093410; /* colours */
extern void *Sprite_DrawTurned();

#ifdef NON_MATCHING
/* A score of up to 4 digits and its unit sign at (x, y); t counts frames,
   and each character pops in one frame after the one to its right,
   shrinking from large to normal size */
void *SixScores_DrawScore(u_long *ot, void *p, s32 x, s32 y, s32 val, s32 t) {
    S80085AB4_C digit = sd_omt_800933F8;
    S80085AB4_C sign = sd_omt_80093404;
    S80085AB4_K col = sd_omt_80093410;
    s32 d[4];
    s32 i, k;

    d[3] = val % 10;
    for (i = 2; i >= 0; i--) {
        val /= 10;
        d[i] = val > 0 ? val % 10 : -1;
    }
    x += 0x24;
    for (i = 4; i >= 0; i--, x -= 8) {
        k = t - i;
        if (k < 0) {
            continue;
        }
        if (i < 4) {
            if (d[i] < 0) {
                continue;
            }
            digit.u = d[i] * 8;
            p = Sprite_DrawTurned(ot, p, &digit, x, y, 0, k < 6 ? (6 - k) * 368 : 0x100, col.digit);
        } else {
            p = Sprite_DrawTurned(ot, p, &sign, x + 5, y, 0, k < 6 ? (6 - k) << 8 : 0x100, col.sign);
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, SixScores_DrawScore);
#endif
