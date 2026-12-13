extern s32 sd_comb_800A4CA8; /* the chosen line */
extern char sd_comb_800991F4[]; /* ">" */
extern s16 sd_comb_8009A908; /* fading in */
extern u16 sd_comb_8009A90A; /* level */
extern void SoundQueue_AddEffect();
extern void s_comb_80095F24();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* A text menu of n lines (NULL = not offered), from (col, row) on. Up and
   down move the choice; returns the line taken with the cross button, -2
   for back, else -1. The choice is green with a ">" before it, or with a
   fading bar if the menu is centred (col < 0). w = NULL: no drawing, no
   sound. */
s32 s_comb_80074750(ShWidget *w, char **lines, s32 n, s32 col, s32 row, s32 keys, s32 prev) {
    ShColor *c = &sd_comb_800A5B38[sd_comb_800A5D34];
    s16 barw = c->unk10 << 5;
    s32 hit = (keys ^ prev) & keys;
    s32 ret, i;
    TILE *t;
    DR_MODE mode;

    n = (s16)n;
    col = (s16)col;
    row = (s16)row;
    if (lines[sd_comb_800A4CA8] == NULL) {
        for (i = 0; i < n && lines[i] == NULL; i++) {
        }
        sd_comb_800A4CA8 = i;
    }
    if (hit & 0x40) {
        ret = sd_comb_800A4CA8;
        if (w != NULL) {
            SoundQueue_AddEffect(0x12, 0x80);
        }
    } else if (hit & 0x8B0) {
        ret = -2;
    } else {
        ret = -1;
        if (hit & 0x1000) {
            if (w != NULL) {
                SoundQueue_AddEffect(0x11, 0x80);
            }
            do {
                if (--sd_comb_800A4CA8 < 0) {
                    sd_comb_800A4CA8 = n - 1;
                }
            } while (lines[sd_comb_800A4CA8] == NULL);
        }
        if (hit & 0x4000) {
            if (w != NULL) {
                SoundQueue_AddEffect(0x11, 0x80);
            }
            do {
                if (++sd_comb_800A4CA8 == n) {
                    sd_comb_800A4CA8 = 0;
                }
            } while (lines[sd_comb_800A4CA8] == NULL);
        }
    }
    if (lines[sd_comb_800A4CA8] == NULL) {
        for (i = 0; i < n && lines[i] == NULL; i++) {
        }
        sd_comb_800A4CA8 = i;
    }
    if (w == NULL) {
        return ret;
    }
    s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
    for (i = 0; i < n; i++) {
        if (lines[i] == NULL) {
            continue;
        }
        if (i == sd_comb_800A4CA8) {
            s_comb_8009624C(sd_comb_800A5D34, 0, 0, 0xFF, 0);
            s_comb_80095F24(w->unk4 + 0xC, sd_comb_800A5D34, lines[i], col, row, 0);
            if (col < 0) {
                if (sd_comb_8009A908 != 0) {
                    sd_comb_8009A90A += 10;
                    if ((s16)sd_comb_8009A90A >= 0x100) {
                        sd_comb_8009A90A = 0xFF;
                        sd_comb_8009A908 = 0;
                    }
                } else {
                    sd_comb_8009A90A -= 10;
                    if ((s16)sd_comb_8009A90A < 0) {
                        sd_comb_8009A90A = 0;
                        sd_comb_8009A908 = -1;
                    }
                }
                t = (TILE *)g_NextPrim;
                setlen(t, 3);
                setcode(t, 0x62);
                t->r0 = t->g0 = t->b0 = sd_comb_8009A90A;
                t->x0 = -barw / 2;
                t->y0 = row * c->unk12 - (D_80058E18 >> 1);
                t->w = barw;
                t->h = c->unk12;
                addPrim(w->unk4, t);
                g_NextPrim = (u32 *)(t + 1);
                SetDrawMode(&mode, 0, 0, GetTPage(0, 1, 0, 0), 0);
                s_comb_80096D78(w->unk4, &mode);
            } else {
                s_comb_80095F24(w->unk4 + 0xC, sd_comb_800A5D34, sd_comb_800991F4, col - 2, row, 0);
            }
            s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
        } else {
            s_comb_80095F24(w->unk4 + 0xC, sd_comb_800A5D34, lines[i], col, row, 0);
        }
        row++;
    }
    return ret;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80074750);
#endif
