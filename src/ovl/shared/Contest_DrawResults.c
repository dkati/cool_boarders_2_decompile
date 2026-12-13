/* for: comb omt sbc1 */
/* What Contest_ShowResults keeps between the frames of the standings screen */
typedef struct {
    s32 mode;
    u8 *table;      /* ShContest: round, run (0 or 1), then the 8 riders */
    s32 who;        /* the player */
    s32 unkC;
    s32 top;        /* first row shown */
    s32 to, from;   /* scrolling, in lines */
    s32 scroll_len, scroll_left;
    s32 left, len;  /* frames of this mode */
    s32 card_left, card_len; /* the picture that says which run it is */
} S800874E0;
typedef struct { TexCell c[12]; } S800874E0_C;
typedef struct { TexCell c[2]; } S800874E0_D;
typedef struct { u8 b[8]; } S800874E0_F;
typedef struct { u8 b[4]; } S800874E0_K;
typedef struct { s32 x[7]; } S800874E0_X;
extern S800874E0_C sd_comb_80099850; /* heading pictures */
extern S800874E0_D sd_comb_800998C8; /* "1st run", "2nd run" */
extern S800874E0_F sd_comb_800998DC; /* font of the round number */
extern S800874E0_K sd_comb_800998E4; /* colour of the bars */
extern S800874E0_X sd_comb_800998E8; /* places of the column headings */
extern s16 sd_comb_8009FF4A;         /* height of a line of trick names */
extern u8 sd_comb_8009FF44[];
extern u8 sd_comb_8009FF54[];
extern u16 g_FrameCount; /* frame counter */
extern void Sound_PlayEffect();
extern void Speech_Say();
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Text();
extern void *func_80012EA0();
extern void *Draw_Panel();
extern void *Contest_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 rank, s16 *e, s32 who, s32 tw);
#define ENTRY(i) (st->table + 0xC + order[i] * 0xA8)        /* rider in place i */
#define TRICK(i) (ENTRY(i) + 6 + *(s32 *)(st->table + 4) * 0x44) /* name, second line at + 0x22 */
#define PIC(cell, X, Y, shade) \
    p = Draw_Sprite(ot, p, X, Y, &(cell), shade); \
    p = Draw_TexturePage(ot, p, (cell).tpage)
#define BAR(X, Y, W, H, rgb, alpha) p = Draw_Panel(ot, p, X, Y, W, H, 2, rgb, alpha, 0)

#ifdef NON_MATCHING
/* One frame of the standings: heading, column titles and the 8 riders in
   order, each with the trick names of this run below. st->mode: 0 = up and
   down scroll, a button leaves; 1 = picture of the run first; 2, 3 = fade in;
   4 = slide in, then 0; 5 = slide out, then -1 (the caller stops); 6 = slide
   in, then 7 = like 0, but a button goes on to the final standings: 8 = the
   trick names close, 9 = a column for the time opens, 10 = wait, 11 = slide
   out. */
void *Contest_DrawResults(u_long *ot, void *p, s32 pad, S800874E0 *st, s32 *order, s32 x, s32 y) {
    s32 row_y[8];
    u8 rgb[4];
    S800874E0_C cells = sd_comb_80099850;
    S800874E0_D cards = sd_comb_800998C8;
    S800874E0_F font = sd_comb_800998DC;
    S800874E0_K grey = sd_comb_800998E4;
    S800874E0_X cols = sd_comb_800998E8;
    s32 mode, time = -1;         /* what follows, -1 = no change */
    s32 scroll = -1, scroll_to = 0;
    s32 shade = 0x80;
    s32 slide = 0;               /* how far off the screen */
    s32 names;                   /* height of the trick names */
    s32 extra = 0;               /* width of the time column, 0..100 */
    s32 arrow = 0;
    s32 run = *(s32 *)(st->table + 4);
    s32 all, last, i, n, v;

    if (st->mode == 8) {
        names = (sd_comb_8009FF4A * 2 + 6) * st->left / st->len;
    } else if (st->mode >= 8 && st->mode < 12) {
        names = 0;
    } else {
        names = sd_comb_8009FF4A * 2 + 6;
    }
    all = 0;
    for (i = 0; i < 8; i++) {
        row_y[i] = all;
        all += 16;
        if (TRICK(i)[0] != 0) {
            all += names;
        }
    }
    last = -1;
    for (i = 7; i >= 0; i--) {
        if (all - 0x90 < row_y[i]) {
            last = i;
        }
    }
    if (st->to > 0x400) {
        /* the first time: start where the player can be seen */
        v = row_y[st->top];
        i = 0;
        if (v >= 0x80) {
            while (i < 7 && v - row_y[i] >= 0x70) {
                i++;
            }
        }
        st->top = i;
        st->to = row_y[i];
        if (st->mode == 0) {
            st->from = st->to;
        }
    }

    mode = st->mode;
    switch (mode) {
    case 0:
    case 7:
        if (pad & 0x840) {
            Sound_PlayEffect(5, 0x80);
            if (st->mode == 0) {
                mode = 5;
                time = 30;
            } else {
                mode = 8;
                time = 15;
                scroll = 15;
                scroll_to = row_y[0];
            }
        } else if (st->scroll_left < 3) {
            if ((pad & 0x1000) && st->top > 0) {
                Sound_PlayEffect(1, 0x80);
                scroll = 12;
                st->top--;
                scroll_to = row_y[st->top];
            } else if ((pad & 0x4000) && st->top < last) {
                Sound_PlayEffect(1, 0x80);
                scroll = 12;
                st->top++;
                scroll_to = row_y[st->top];
            }
        }
        break;
    case 10:
        if (pad & 0x840) {
            Sound_PlayEffect(5, 0x80);
            mode = 11;
            time = 30;
        }
        break;
    case 2:
    case 3:
        if (st->left == 0) {
            mode = 0;
            time = 0;
        }
        break;
    case 4:
    case 6:
        if (st->left == 0) {
            mode = st->mode == 4 ? 0 : 7;
            time = 0;
            Speech_Say(order[st->who + 8] + 0x11); /* the speaker tells the place */
        }
        break;
    case 5:
    case 11:
        if (st->left == 0) {
            mode = -1;
            time = 0;
        }
        break;
    case 8:
        if (st->left == 0) {
            mode = 9;
            time = 20;
        }
        break;
    case 9:
        if (st->left == 0) {
            mode = 10;
            time = 0;
            if (order[st->who + 8] == 0) {
                Speech_Say(0x19);
            } else if (order[st->who + 8] == 7) {
                Speech_Say(0x1F);
            }
            Speech_Say(0x20);
        }
        break;
    case 1:
        if (st->left == 0 || (st->left < 60 && (pad & 0x840))) {
            mode = 3;
            time = 30;
            scroll_to = 0x1000;
            scroll = 60;
            st->card_left = 91;
        }
        break;
    }

    n = st->len;
    switch (st->mode) {
    case 1:
        shade = 0;
        break;
    case 2:
    case 3:
        shade = ((n - st->left) << 7) / n;
        break;
    case 0:
    case 7:
        arrow = 0x80;
        break;
    case 9:
        extra = 100 - st->left * st->left * 100 / (n * n);
        break;
    case 10:
        extra = 100;
        arrow = 0x80;
        break;
    case 4:
    case 6:
        slide = st->left * st->left * 320 / (n * n);
        break;
    case 11:
        extra = 100;
        /* fallthrough */
    case 5:
        v = n - st->left + 1;
        slide = v * v * 320 / (n * n);
        break;
    }

    if (st->card_left > 0) {
        /* "1st run" or "2nd run" in the middle, fading in and out */
        POLY_FT4 *q = p;
        TexCell *c = &cards.c[run];

        v = st->card_len - st->card_left;
        v = v < 30 ? (v << 7) / 30 : st->card_left < 30 ? (st->card_left << 7) / 30 : 0x80;
        setPolyFT4(q);
        MENU_PIC(q, c->u, c->v, c->u + c->w - 1, c->v + c->h - 1, x + 0xA0 - c->w / 2, y + 0x50,
                 x + 0xA0 - c->w / 2 + c->w, y + 0x50 + c->h);
        q->clut = c->clut;
        q->tpage = c->tpage;
        setRGB0(q, v, v, v);
        setSemiTrans(q, 1);
        addPrim(ot, q);
        p = q + 1;
    }

    /* heading: "standings", the run and the round */
    PIC(cells.c[0], x + 0x10 + slide, y + 0x10, (u8)shade);
    BAR(x + 0x10 + slide, y + 0x10, cells.c[0].w, cells.c[0].h, &grey, shade);
    PIC(cells.c[run + 1], x + 0x10 - slide, y + 0x27, (u8)shade);
    BAR(x + 0x10 - slide, y + 0x27, cells.c[1].w, cells.c[1].h, &grey, shade);
    PIC(cells.c[10], x + 0xB0 + slide, y + 0x10, (u8)shade);
    rgb[0] = rgb[1] = rgb[2] = shade;
    v = *(s32 *)st->table;
    p = func_80012EA0(ot, p, &font, 0x7472, x + 0xE4 + slide, y + 0x10, v + 1, rgb);
    BAR(x + 0xB0 + slide, y + 0x10, cells.c[10].w + (v < 9 ? 8 : 16) + 4, cells.c[10].h, &grey, shade);
    if (arrow != 0) {
        /* "press a button", pulsing */
        v = (g_FrameCount & 0x1F) - 16;
        PIC(cells.c[11], x + 0xD0, y + 0x2B, (u8)((v < 0 ? -v : v) * 9 + 0x30));
    }

    /* column titles; the time pushes the points of the two runs out */
    for (i = 0; i < 5; i++) {
        if (i < 3 || extra == 0) {
            PIC(cells.c[i + 3], x + 0x10 + slide + cols.x[i], y + 0x3E, (u8)shade);
        }
    }
    PIC(cells.c[8], x + 0x10 + slide + cols.x[5] - extra, y + 0x3E, (u8)shade);
    BAR(x + 0x10 + slide, y + 0x3E, 0x120 - extra, 12, &grey, shade);
    if (extra != 0) {
        PIC(cells.c[9], x + 0x10 + slide + cols.x[6] - extra, y + 0x3E, 0x80);
        BAR(x + 0x148 + slide - extra, y + 0x3E, 0x40, 12, &grey, shade);
    }

    /* the riders; v = lines scrolled past this row */
    v = st->to;
    if (st->scroll_left >= 0 && st->mode != 5 && st->mode != 11) {
        if (st->mode == 8) {
            v -= (st->to - st->from) * st->scroll_left / st->scroll_len;
        } else {
            v -= (st->to - st->from) * (st->scroll_left * st->scroll_left) / (st->scroll_len * st->scroll_len);
        }
    }
    for (i = 0; i < 8 && 0x4E - v <= 0xF0; i++) {
        if (v < 16) {
            slide = -slide; /* they come from both sides in turn */
            p = Contest_DrawRow(ot, p, x + slide, y + 0x4E - v, i, (s16 *)ENTRY(i), order[i], extra);
            rgb[0] = i * 0x40 / 7 + 0x40;
            rgb[1] = (7 - i) * 0x80 / 7 + 0x20;
            rgb[2] = 0x18;
            if (order[i] == st->who) {
                n = ~g_FrameCount & 0x1F;
                rgb[0] += (0xC0 - rgb[0]) * n / 32;
                rgb[1] += (0xC0 - rgb[1]) * n / 32;
                rgb[2] = n * 0xA8 / 32 + 0x18;
            }
            BAR(x + 0x10 + slide, y + 0x4E - v, 0x120 - extra, 12, rgb, 0x80);
            if (extra > 0) {
                BAR(x + 0x148 + slide - extra, y + 0x4E - v, 0x40, 12, rgb, 0x80);
            }
        }
        v -= 16;
        if (TRICK(i)[0] != 0) {
            /* two lines, as far as they are open */
            n = v - names + sd_comb_8009FF4A * 2 + 6;
            if (n < 16 && sd_comb_8009FF4A < names) {
                p = Draw_Text(ot, p, sd_comb_8009FF44, 0x733E, x + 0x10 + slide, y + 0x4E - n, TRICK(i),
                                  sd_comb_8009FF54, 0);
            }
            n -= sd_comb_8009FF4A;
            if (n < 16 && names > 0) {
                p = Draw_Text(ot, p, sd_comb_8009FF44, 0x733E, x + 0x10 + slide, y + 0x4E - n, TRICK(i) + 0x22,
                                  sd_comb_8009FF54, 0);
            }
            v -= names;
        }
    }

    if (st->scroll_left > 0) {
        st->scroll_left--;
    }
    if (st->left > 0) {
        st->left--;
    }
    if (st->card_left > 0) {
        st->card_left--;
    }
    if (time >= 0) {
        st->left = time;
        st->len = time;
    }
    if (scroll >= 0) {
        st->scroll_left = scroll;
        st->scroll_len = scroll;
        st->from = st->to;
        st->to = scroll_to;
    }
    st->mode = mode;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_DrawResults);
#endif
#undef ENTRY
#undef TRICK
#undef PIC
#undef BAR
