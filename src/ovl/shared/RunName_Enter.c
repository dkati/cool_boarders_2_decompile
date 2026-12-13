/* for: bp comb free hp omt tm vs */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S8008C29C_DB;
typedef struct { u8 b[8]; } S8008C29C_F;
typedef struct { u8 b[4]; } S8008C29C_K;
/* who: the course; first, res: which of the three tables and the results */
#if defined(OVL_HP) || defined(OVL_TM)
#define NE_ARGS void *wheel, u32 *name, s32 place
#define NE_ROW place
#define NE_NO_TITLE
#elif defined(OVL_OMT)
#define NE_ARGS void *wheel, u32 *name, s32 who, s32 place
#define NE_ROW (place != 0 ? place + 2 : 0)
#else
#define NE_ARGS void *wheel, u32 *name, s32 first, s32 who, s32 *res
#define NE_ROW res[3 + first]
#endif
#if OVL_RIDER == 0 || defined(OVL_BP)
#define NE_CLOSE 0x11
#else
#define NE_CLOSE 0x5A
#endif
#ifdef OVL_TM
#define NE_CELL NameEntry_DrawCell2
#define NE_LEFT 0x59
#define NE_LINE 0x1C
extern DR_TPAGE *NameEntry_DrawCell2(u_long *ot, TILE_16 *tile, s32 row, s32 col, u8 *rgb);
#else
#define NE_CELL NameEntry_DrawCell
#define NE_LEFT -0x20
#define NE_LINE 0x16
extern void *NameEntry_DrawCell();
#endif
#ifdef NE_NO_TITLE
#define NE_PLATE (&sd_comb_80099B90)
extern TexCell sd_comb_80099B90;
#else
#define NE_PLATE sd_comb_80099B84
extern u8 sd_comb_80099B84[0xC]; /* title plate */
extern u8 sd_comb_80099B90[8];   /* title font */
extern u8 sd_comb_80099B98[4];   /* title colour */
extern char *g_CourseNames[];
extern void *Draw_Text();
#endif
extern s16 g_DrawBuffer;
extern u16 g_FrameCount;
extern u8 D_80047D6C[];   /* the characters of the wheel */
extern u8 g_SetupPlayerName[];   /* the last name used */
extern void Screen_InitBuffers();
extern u32 Pad_Read(s32 port, u8 *info);
extern void Sound_PlayEffect();
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Mesh2D_Draw();
#if defined(OVL_HP)
extern void *HalfPipeRecords_DrawTable();
#elif defined(OVL_TM)
extern void *ParkRecords_DrawTable(u_long *ot, void *p, s32 x, s32 y, s32 sel, s32 glow);
#elif defined(OVL_OMT)
extern void *BigAirRecords_DrawTable(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 sel, s32 glow);
#else
extern void *CourseRecords_DrawTimes();
extern void *CourseRecords_DrawTricks();
extern void *CourseRecords_DrawTotals();
#endif

#ifdef NON_MATCHING
/* Enter a name for the records: a wheel of 48 letters in the middle turned
   with left and right, X picks one, which flies to its place in the table, O
   or the triangle takes it back; the last sign (0x2F) or the fourth letter
   ends it. `name` gets four characters, '@' for an empty one; the last name
   used is filled in at the start. place: which line of the table is new. */
void RunName_Enter(NE_ARGS) {
    S8008C29C_DB db[2];
    u_long ot0[3], ot1[3];
    u8 rgb[4];
    u8 letter[4]; /* the letters picked */
    s32 fly[4];   /* frames until each has arrived, -1: it has */
    TexCell plate = *(TexCell *)NE_PLATE;
#ifndef NE_NO_TITLE
    S8008C29C_F font = *(S8008C29C_F *)sd_comb_80099B90;
    S8008C29C_K col = *(S8008C29C_K *)sd_comb_80099B98;
#endif
    S8008C29C_DB *d;
    s32 buf, i, v, dx;
    s32 n = 0;       /* letters picked */
    s32 turn = 0;    /* 16 to 1 or -16 to -1: the wheel is turning */
    s32 glow = 0;    /* of the new line */
    s32 hold = 0;    /* frames until a held button counts again */
    s32 close = -1;  /* frames until the end */
    s32 pad = -1, old, hit;
    u8 cur, prev = 0;
    s32 row = NE_ROW;

    Screen_InitBuffers(db, 0x2000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    if (g_SetupPlayerName[0] != 0) {
        cur = 0x2F;
        *name = *(u32 *)g_SetupPlayerName;
    } else {
        *name = 0x40404040;
        cur = 0;
    }
    for (i = 3; i >= 0; i--) {
        letter[i] = 0;
        fly[i] = -1;
    }
    buf = g_DrawBuffer;
    do {
        old = pad;
        pad = Pad_Read(0, 0);
        hit = pad ^ (old & pad);
        if (!(pad & 0xA000)) {
            hold = 0;
        }
        if (close < 0) {
            if (((pad & 0x2000) && hold < 2) || (hit & 0x2000)) {
                Sound_PlayEffect(0x13, 0x80);
                turn = 0x10;
                prev = cur;
                cur = (cur + 1) % 48;
                hold = hold != 0 ? 0xC : 0x18;
            }
            if (((pad & 0x8000) && hold < 2) || (hit & 0x8000)) {
                Sound_PlayEffect(0x13, 0x80);
                turn = -0x10;
                prev = cur;
                cur = (cur + 47) % 48;
                hold = hold != 0 ? 0xC : 0x18;
            }
            if (hit & 0x40) {
                letter[n] = cur;
                fly[n] = 0x10;
                if (n == 3 || cur == 0x2F) {
                    close = NE_CLOSE;
                } else {
                    for (i = n; i < 4; i++) {
                        ((u8 *)name)[i] = '@';
                    }
                }
                if (cur == 0x2F) {
                    Sound_PlayEffect(0x16, 0x80);
                    glow = 0x20;
                } else {
                    Sound_PlayEffect(0x14, 0x80);
                }
                n++;
            }
        } else if (hit & 0x800) {
            close = 1;
        }
        if ((hit & 0x30) && n > 0 && close < 0 && n < 4) {
            Sound_PlayEffect(0x15, 0x80);
            n--;
            close = -1;
            fly[n] = -1;
            ((u8 *)name)[n] = '@';
        }
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = Draw_Sprite(d->ot + 1, d->cur, 0x10, 0x10, &plate, 0x80);
        d->cur = Draw_TexturePage(d->ot + 1, d->cur, plate.tpage);
#ifndef NE_NO_TITLE
        d->cur = Draw_Text(d->ot + 1, d->cur, &font, 0x733E, 0x80, 0x18, g_CourseNames[who], &col, 0);
#endif
        v = glow * 0xFF / 32;
#if defined(OVL_HP)
        d->cur = HalfPipeRecords_DrawTable(d->ot + 1, d->cur, 0, 0, place, v);
#elif defined(OVL_TM)
        d->cur = ParkRecords_DrawTable(d->ot + 1, d->cur, 0, 0, place, v);
#elif defined(OVL_OMT)
        d->cur = BigAirRecords_DrawTable(d->ot + 1, d->cur, who - 10, 0, 0, place, v);
#else
        switch (first) {
        case 0:
            d->cur = CourseRecords_DrawTimes(d->ot + 1, d->cur, who, 0, 0, 0x100, res, v);
            break;
        case 1:
            d->cur = CourseRecords_DrawTricks(d->ot + 1, d->cur, who, 0, 0, 0x100, res, v);
            break;
        case 2:
            d->cur = CourseRecords_DrawTotals(d->ot + 1, d->cur, who, 0, 0, 0x100, res, v);
            break;
        }
#endif
        if (close < 0) {
            /* the place of the next letter: red, green, blue in turn */
            v = (g_FrameCount + 0x10) % 32 - 0x10;
            if (v < 0) {
                v = -v;
            }
            i = g_FrameCount / 32 - g_FrameCount / 96 * 3;
            rgb[0] = i == 0 ? v * 12 : v * 4;
            rgb[1] = i == 1 ? v * 12 : v * 4;
            rgb[2] = i == 2 ? v * 12 : v * 4;
            d->cur = NE_CELL(d->ot + 2, d->cur, row, n, rgb);
        }
        dx = 0;
        if (turn != 0) {
            v = turn < 0 ? -turn : turn;
            rgb[2] = v >= 8 ? (v - 8) * 12 : 0;
            rgb[0] = v * 6;
            rgb[1] = rgb[2];
            d->cur = Mesh2D_Draw(d->ot + 2, d->cur, wheel, 0xA0, 0x78, prev, 0x1000, rgb);
            if (turn > 0) {
                rgb[1] = v < 9 ? (8 - v) * 12 : 0;
                turn--;
                dx = turn * turn;
                rgb[2] = (0x10 - v) * 6;
                rgb[0] = rgb[1];
            } else {
                rgb[2] = v < 9 ? (8 - v) * 12 : 0;
                turn++;
                dx = -turn * turn;
                rgb[1] = (0x10 - v) * 6;
                rgb[0] = rgb[2];
            }
        } else {
            rgb[0] = rgb[1] = rgb[2] = 0x60;
        }
        if (close < 0) {
            d->cur = Mesh2D_Draw(d->ot + 2, d->cur, wheel, dx + 0xA0, 0x78, cur, 0x1000, rgb);
        }
        for (i = 0; i < 4; i++) {
            if (fly[i] < 0) {
                continue;
            }
            if (letter[i] < 0x2F) {
                v = 0x10 - fly[i];
                rgb[0] = rgb[1] = rgb[2] = i < 3 ? v * 0xFF / 16 : v * 0x9F / 16 + 0x60;
                d->cur = Mesh2D_Draw(d->ot + 2, d->cur, wheel, (NE_LEFT + i * 0x10) * v / 16 + 0xA0,
                                       ((row + 1) * NE_LINE - 0x34) * v / 16 + 0x78, letter[i],
                                       fly[i] * 0xE0 + 0x200, rgb);
                if (--fly[i] == -1) {
                    ((u8 *)name)[i] = D_80047D6C[letter[i]];
                    glow = 0x10;
                    if (i == 3) {
                        glow = 0x20;
                        Sound_PlayEffect(0x16, 0x80);
                    }
                }
            } else {
                rgb[0] = rgb[1] = rgb[2] = fly[i] * 6;
                d->cur = Mesh2D_Draw(d->ot + 2, d->cur, wheel, 0xA0, 0x78, letter[i],
                                       (0x10 - fly[i]) * 0x140 + 0x1000, rgb);
                fly[i]--;
            }
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        g_FrameCount++;
        if (close > 0) {
            close--;
        }
        if (glow > 0) {
            glow--;
        }
        if (hold > 0) {
            hold--;
        }
    } while (close != 0);
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RunName_Enter);
#endif
#undef NE_ARGS
#undef NE_ROW
#undef NE_NO_TITLE
#undef NE_CLOSE
#undef NE_CELL
#undef NE_LEFT
#undef NE_LINE
#undef NE_PLATE
