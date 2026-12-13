#define OVL_MODE_SEL
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/mode_sel/nonmatchings/mode_sel"

/* The mode menu: the title, the choice of what to ride, the options, the records.
   Items: 0 competition, 1 big air, 2 half pipe, 3 free style, 4 board park,
   5 options; an item with two words is opened first: | 0x10 the left word, | 0x20
   the right one. | 0x8000 chosen, | 0x4000 back to the title */
extern s32 D_8005AB5C;         /* link cable: 1 leads, 2 follows, -1 broken */
extern u32 *D_80058ACC;        /* next free primitive */
extern u16 D_80047D10;         /* save to the memory card without asking */
extern u16 g_PhraseVolume, g_EffectVolume, g_MusicVolume; /* volumes */
extern u8 D_800714B8, D_800714BC; /* link cable: this side's state, the other's */
extern s16 D_800714A0;         /* -1: no pad in port 2 */
extern s16 D_80082C7E;         /* the options are open */
typedef struct { u8 b[26]; } ModeSaved;
typedef struct { u8 b[10]; } ModeSaved2;
extern ModeSaved D_80082C48;   /* name and progress as they are on the card */
extern ModeSaved2 D_80082C68;  /* and the volumes */
extern ModeSaved2 g_CdVolume;
extern u32 *D_80071510[6][72]; /* the moving pictures of the items; 5: snow on the screen */
extern s16 D_80071BD0[6];      /* pictures of each */
extern u16 sd_main_sel_8007CDA6, sd_main_sel_8007CDAA, sd_main_sel_8007CDAE, sd_main_sel_8007CDB0;
extern void *sd_main_sel_8007AE1C[2];
extern s16 sd_main_sel_8007AE24, sd_main_sel_8007CDA4;
extern int rand();
extern int strlen();
extern int sprintf();
extern s32 func_80045300();    /* memcmp */
extern void Sound_LoadFromMemory();   /* sound: load */
extern void Sound_PlayEffect();   /* sound: effect */
extern void Sound_PlayPhraseOn();   /* sound: voice */
extern void Sound_SetVolumes();   /* sound: volumes */
extern void Music_Play();   /* music: play */
extern void Music_Stop();   /* music: stop */
extern void *func_8001579C(void);
extern void func_80018264(void);
extern void func_8001BF08();
extern s32 func_8001C208(GameState *state, s16 arg1);
extern s32 func_8001C628(GameState *state);
extern s32 func_8001C67C(GameState *state, s32 arg1);
extern void func_8001E414(void);
extern s32 func_8001EEE0(u16 *img);
extern s32 func_8001EFE4(u16 *img, s32 x, s32 y, s32 cx, s32 cy);
extern void func_8002F688();
extern void func_8002F750();
extern void FntFlush();
extern void GsSortClear();
extern void GsSwapDispBuff();
extern void GsClearOt();
#ifdef PORT
int port_skip_intro(void); /* port/disc.c */
#endif
void s_mode_sel_800681B0(s32 i);
void s_main_sel_8005BA2C(ShGsOT *ot);
void s_main_sel_8005BE14(void);
extern s16 s_main_sel_80079CD4();
extern u8 s_main_sel_80079E38(void);
void *s_main_sel_8006917C(ShGsOT *ot, void *p);
void *func_80064B04(ShGsOT *ot, void *p, s16 sel);
void *s_main_sel_8005EE0C(ShGsOT *ot, void *p, s16 sel);
void *func_80065978(ShGsOT *ot, void *p, char *text, s16 x, s16 y, u16 on);
void *s_main_sel_8006E608(ShGsOT *ot, void *p, s16 sel);
void *s_main_sel_8007438C(ShGsOT *ot, void *p, s32 x, s32 y, s16 button);
void s_hp_8008836C(s32 mark);
s16 func_8005B3C8(s16 state);
void func_8005B7D4(ShGsOT *ot);
void func_8005BF1C(s16 item, s16 word);
void *func_8005C078(ShGsOT *ot, void *p);
void func_8005C7D4(ShGsOT *ot);
s16 func_8005CA78(s16 state);
void func_8005CC60(s16 reset);
s16 func_8005CE90(s16 state);
void func_8005D078(s16 state);
void func_8005D0FC(u32 *file);
void *func_8005E560(ShGsOT *ot, void *p, s16 state);
void *func_8005E7D4(ShGsOT *ot, void *p, s16 state, s16 *at);
void *func_8005E85C(ShGsOT *ot, void *p, s16 state);
void *func_8005F9C0(ShGsOT *ot, void *p, s16 state);
void *func_80060B34(ShGsOT *ot, void *p, s16 state);
void *func_80060F38(ShGsOT *ot, void *p, s16 state);
void *func_80062110(ShGsOT *ot, void *p);
void *func_80062544(ShGsOT *ot, void *p, s16 state, s16 *at);
void *func_80062B00(ShGsOT *ot, void *p, s16 state, s16 *at);
void *func_800630C0(ShGsOT *ot, void *p, s16 *at);
void *func_8006348C(ShGsOT *ot, void *p, s16 state, s16 *at);
void *func_800638D8(ShGsOT *ot, void *p, s16 letter, s16 x, s16 y, SVECTOR *turn);
void *func_80063C58(ShGsOT *ot, void *p, s16 state);
void *func_80063FC4(ShGsOT *ot, void *p);
void *func_800641F0(ShGsOT *ot, void *p, s16 n, s16 state);
void func_80064504(u32 *tim, s16 x, s16 y, s16 cx, s16 cy);
s16 func_80064668(ShGsOT *ot);
void *func_800648B4(ShGsOT *ot, void *p, s16 sel);
void *func_80065094(ShGsOT *ot, void *p, s16 sel);
void *func_800652E0(ShGsOT *ot, void *p, s16 sel);
void *func_80065530(ShGsOT *ot, void *p, s16 sel);
s16 func_80065BD4(s16 sel);
void func_80065D70(ShGsOT *ot);
void func_80066018(ShGsOT *ot);
void func_80066208(ShGsOT *ot);
void *func_800665D0(ShGsOT *ot, void *p, s16 sel);
void *func_80066B4C(ShGsOT *ot, void *p, s16 *value, s16 sel);
void *func_8006717C(ShGsOT *ot, void *p, u8 *name, s16 pos);
void *func_800672D0(ShGsOT *ot, void *p, char *text, u16 x, u16 y);
void *func_80067878(ShGsOT *ot, void *p, s16 *state);
void *func_80068140(ShGsOT *ot, void *p);
s32 func_80068B2C(s32 closing, s32 course, s32 item, s32 *news);
void *func_80068E34(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y);
void func_8006B7DC(s32 course, s32 mark);
void *func_8006BAB4(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y);
void func_8006CD48(s32 mark);
void *func_8006D008(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y);

#ifdef NON_MATCHING
/* A picture of this menu: page (with depth and blending), palette, corners in the
   page and on the screen */
typedef struct {
    s16 deep, abr, px, py, cx, cy;
    u8 u0, v0, u1, v1;
    s16 x0, y0, x1, y1;
} ModePic;

/* Draw it moved by (x, y) and grow pixels larger on each side, in list entry n */
static void *_pic(ShGsOT *ot, void *p, const ModePic *c, s32 x, s32 y, s32 grow, s32 shade, s32 semi, s32 n) {
    POLY_FT4 *q = p;

    setlen(q, 9);
    setcode(q, semi ? 0x2E : 0x2C);
    q->tpage = GetTPage(c->deep, c->abr, c->px, c->py);
    q->clut = GetClut(c->cx, c->cy);
    q->r0 = q->g0 = q->b0 = shade;
    MENU_PIC(q, c->u0, c->v0, c->u1, c->v1, c->x0 + x - grow, c->y0 + y - grow, c->x1 + x + grow, c->y1 + y + grow);
    addPrim(&ot[GsGetActiveBuff()].org[n], q);
    return q + 1;
}

/* A picture as a sprite: its page follows as a primitive of its own */
static void *_sprite(ShGsOT *ot, void *p, s32 deep, s32 px, s32 py, s32 cx, s32 cy, s32 u, s32 v,
                     s32 x, s32 y, s32 w, s32 h, s32 semi) {
    SPRT *s = p;
    DR_TPAGE *d = (DR_TPAGE *)(s + 1);
    u32 new_gpu = GetGraphType() == 1 || GetGraphType() == 2;

    setlen(s, 4);
    setcode(s, semi ? 0x66 : 0x64);
    s->r0 = s->g0 = s->b0 = 0x7F;
    s->clut = GetClut(cx, cy);
    s->u0 = u;
    s->v0 = v;
    s->x0 = x;
    s->y0 = y;
    s->w = w;
    s->h = h;
    addPrim(&ot[GsGetActiveBuff()].org[15], s);
    setlen(d, 1);
    d->code[0] = new_gpu ? 0xE1001000 | (GetTPage(deep, 0, px, py) & 0x27FF)
                         : 0xE1000400 | (GetTPage(deep, 0, px, py) & 0x9FF);
    addPrim(&ot[GsGetActiveBuff()].org[15], d);
    return d + 1;
}

/* Name, progress and volumes as they are now count as saved */
static void _set_saved(void) {
    D_80082C48 = *(ModeSaved *)&g_Setup->unk2C;
    D_80082C68 = g_CdVolume;
}

static s32 _linked(void) {
    return D_8005AB5C == 1 || D_8005AB5C == 2;
}
#endif

#ifdef NON_MATCHING
/* state: unk8 the moving pictures, unkC[0] the menu's pictures, unkC[1] those with
   the link cable, unkC[3], unkC[4] sounds. Returns the next part of the game */
s16 ovl_mode_sel_entry(GameState *state) {
    ShGsOT ot[2];
    RECT area;
    s16 card = 0;      /* the memory card (func_80067878); -1 has loaded */
    s32 asked = 0;
    s32 link_picture = 0;
    s16 item;
    s32 how;           /* 1 go, 2 link cable, 3 the demonstrations, -1 nobody plays */
    s32 all, more, i, r;
    void *image;

    Sound_LoadFromMemory(state->unkC[3], 2, state->unkC[4], 3);
    func_8001F378((void *)state->unkC[3]);
    func_8001F378((void *)state->unkC[4]);
#ifdef PORT
    if (!port_skip_intro()) /* cb2.ini */
#endif
    s_mode_sel_800681B0(0); /* the opening movie */
    SetDispMask(0);
    s_main_sel_8005BA2C(ot);
    func_8005D0FC((u32 *)state->unk8);
    g_Setup->unk2A = 9;
    image = func_8001579C();
    _set_saved();
    for (i = 0; i < 2; i++) {
        g_Setup->sel[i].v[0] = 0;
        g_Setup->sel[i].v[1] = 0;
        g_Setup->sel[i].v[2] = i;
        g_Setup->sel[i].v[3] = i;
        g_Setup->sel[i].v[4] = 0;
    }
    g_Setup->unk14 = 0;
    g_Setup->unk16 = 0;
    g_Setup->mode = 0;
    g_Setup->unk24 = 0;
    g_Setup->unk26 = 0;
    g_Setup->unk28 = 0;

    do {
        how = 0;
        item = 0;
        Sound_PlayPhraseOn(0x20000, 0);
        D_800714B8 = 0;
        D_800714BC = 0;
        func_8001EEE0((u16 *)state->unkC[0]);
        area.x = 0;
        area.y = 0;
        area.w = 0x140;
        area.h = 0x200;
        ClearImage(&area, 0, 0, 0);
        DrawSync(0);
        D_80058ACC = func_8005C078(ot, D_80058ACC);
        func_8005C7D4(ot);
        SetDispMask(1);
        func_8005CC60(1);

        for (i = 0;;) { /* the title */
            if (_linked()) {
                if (!link_picture) {
                    link_picture = 1;
                    func_8001EEE0((u16 *)state->unkC[1]);
                    DrawSync(0);
                    func_8001E414();
                }
            } else if (link_picture) {
                link_picture = 0;
                func_8001EEE0((u16 *)state->unkC[0]);
                DrawSync(0);
            }
            D_80058ACC = func_80068140(ot, func_8005C078(ot, D_80058ACC));
            func_8005C7D4(ot);
            if (!_linked() && ++i >= 601) {
                how = -1;
                break;
            }
            if (sd_main_sel_8007CDAE & 0x840) {
                Sound_PlayPhraseOn(0x20000, 1);
                D_800714B8 = 1;
                break;
            }
            if (D_800714BC == 1) {
                D_800714B8 = 1;
                break;
            }
        }
        if (how == -1) {
            break;
        }
        if (_linked()) {
            for (i = 0; i < 15; i++) { /* until the other side has started too */
                D_80058ACC = func_8005C078(ot, D_80058ACC);
                func_8005C7D4(ot);
                if (D_800714BC == 1 && D_800714B8 == 1) {
                    break;
                }
            }
            how = 2;
            break;
        }

        Music_Play(2, 2);
        D_800714B8 = 0xFF;
        D_800714BC = 0xFF;
        func_8001BF08();
        for (;;) { /* the menu */
            if (card != 0) {
                D_80058ACC = func_80067878(ot, D_80058ACC, &card);
            }
            D_80058ACC = func_8005E7D4(ot, D_80058ACC, item, 0);
            D_80058ACC = func_8005E560(ot, D_80058ACC, item);
            func_8005C7D4(ot);
            if (card < 0) {
                how = 1;
                break;
            }
            if (card > 0) {
                continue;
            }
            item = func_8005B3C8(item);
            all = func_8005CA78(item);
            more = func_8005CE90(item);
            func_8005CC60(0);
            func_8005D078(item);
            if (item & 0x8000) {
                if ((item & 0xFF) == 0x20) { /* go on with the saved competition */
                    card = 5;
                    item &= 0xF;
                    continue;
                }
                if ((item & 0xF) == 5) {
                    r = func_80064668(ot);
                    how = r == 1 ? 0 : r == 2 ? 3 : r;
                    item &= 0xF;
                    if (how != 0) {
                        break;
                    }
                    continue;
                }
                if (g_Setup->unk34 < 10 && all && (sd_main_sel_8007CDA6 & 0xF)) {
                    Sound_PlayPhraseOn(0x20000, 1);
                    g_Setup->unk34 = 10;
                }
                if (g_Setup->unk36 < 10 && more && (sd_main_sel_8007CDA6 & 0xF)) {
                    Sound_PlayPhraseOn(0x20000, 0x10);
                    g_Setup->unk36 = 10;
                    g_Setup->unk3C = 1;
                    g_Setup->unk26 = 1;
                }
                if (D_80047D10 != 0 && !asked) { /* save first */
                    card = 2;
                    item = (item & 0xFF) | 0x8000;
                    asked = 1;
                    continue;
                }
                how = 1;
                break;
            }
            if (item & 0x4000) {
                break;
            }
        }
        Music_Stop();
    } while (how == 0);

    func_8001F378((void *)state->unk8);
    func_8001F378((void *)state->unkC[0]);
    func_8001F378((void *)state->unkC[1]);
    if (how == 3) {
        r = func_8001C628(state);
    } else if (how == 2) {
        g_Setup->mode = 4;
        g_Setup->unk14 = 0;
        g_Setup->unk22 = 0;
        func_8001C208(state, 2);
        r = 3;
    } else if (how == -1) {
        g_Setup->mode = 2;
        func_8001C67C(state, 2);
        r = 3;
    } else {
        func_8005BF1C(item & 0xF, (item & 0xF0) >> 4);
        if (g_Setup->mode == 0 && g_Setup->stage == 0) {
            s_mode_sel_800681B0(1); /* a new competition */
        } else {
            func_8001EFE4(image, 0x300, 0x1FF, 0x360, 0);
            func_8005B7D4(ot);
        }
        if (g_Setup->mode == 6) {
            func_8001C67C(state, 0);
            r = 6;
        } else {
            r = func_8001C208(state, 2);
        }
        if (g_Setup->mode == 0) {
            r = g_Setup->stage != 0 ? 6 : 3;
        }
    }
    DrawSync(0);
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_mode_sel_entry);
#endif

#ifdef NON_MATCHING
static void _cheer(void) {
    Sound_PlayPhraseOn(0x20000, rand() % 2 + 15);
}
#endif

#ifdef NON_MATCHING
/* A frame's buttons in the menu. Returns the new state. Held with the choice,
   buttons 4 and 8 switch on what has been won (unk3E: unk24, unk3C: unk26) */
s16 func_8005B3C8(s16 state) {
    static const u8 up[6] = {4, 3, 1, 0, 2, 2};
    static const u8 down[6] = {3, 2, 4, 1, 0, 0};
    s32 press = sd_main_sel_8007CDAE;
    s32 held = sd_main_sel_8007CDA6;
    s32 heard = 0;

    if (state & 0x8000) {
        return state;
    }
    if (press & 0x840) {
        state |= state == 0 || state == 1 || state == 3 ? 0x10 : 0x8000;
        if (state & 0x8000) {
            if ((state & 0x1F) == 0x10) {
                if (g_Setup->unk3E != 0 && (held & 4)) {
                    g_Setup->unk24 = 1;
                    g_Setup->unk2A = 10;
                    _cheer();
                    heard = 1;
                } else if (g_Setup->unk3C != 0 && (held & 8)) {
                    g_Setup->unk26 = 1;
                    _cheer();
                    heard = 1;
                }
            } else if ((state & 0x30) && (state & 0xF) == 3) {
                if (g_Setup->unk28 != 0) {
                    heard = 1;
                    Sound_PlayPhraseOn(0x20000, 1);
                }
                if (g_Setup->unk3C != 0 && (held & 8)) {
                    g_Setup->unk26 = 1;
                    if (!heard) {
                        _cheer();
                        heard = 1;
                    }
                }
            }
        }
        if ((state & 0xF) == 3 && (state & 0x20) && D_800714A0 != 0) { /* no second pad */
            Sound_PlayEffect(6, 0x7F);
            state &= 0x7FFF;
            heard = 1;
        }
        if (!heard) {
            Sound_PlayEffect(4, 0x7F);
        }
    } else if (press & 0x30) {
        state = state & 0xF0 ? state & 0xF : state | 0x4000;
        Sound_PlayEffect(5, 0x7F);
    } else if (press & 0x5000) {
        if (state < 6) {
            state = press & 0x1000 ? up[state] : down[state];
            Sound_PlayEffect(0, 0x7F);
        }
    } else if (!(state & 0xF0)) {
        if ((press & 0xA000) && (state == 4 || state == 5)) {
            state = 9 - state;
            Sound_PlayEffect(0, 0x7F);
        }
    } else {
        if (press & 0x8000) {
            state = (state & 0xF) | (state & 0x10 ? 0x20 : 0x10);
            Sound_PlayEffect(3, 0x7F);
        }
        if (press & 0x2000) {
            state = (state & 0xF) | (state & 0x10 ? 0x20 : 0x10);
            Sound_PlayEffect(3, 0x7F);
        }
    }
    return state;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005B3C8);
#endif

#ifdef NON_MATCHING
/* The end of the menu: its picture breaks into pieces that fall off the loading
   picture, the bar with the last two items drops out below */
void func_8005B7D4(ShGsOT *ot) {
    s16 at[4] = {0, 0, 0, 0};
    s16 cx[9][7], cy[9][7];       /* the corners of the pieces */
    s16 x[48], y[48], vx[48], vy[48];
    s32 buf = GsGetActiveBuff();
    s32 i, j, n, r, t, left;
    RECT area;
    POLY_FT4 *q;

    area.x = 0;
    area.y = buf ? 0x100 : 0;
    area.w = 0x140;
    area.h = 0x100;
    GsClearOt(0, 0, &ot[buf]);
    func_8002F750(sd_main_sel_8007AE1C[buf]);
    D_80058ACC = func_8005E560(ot, D_80058ACC, 7);
    DrawSync(0);
    GsSortClear(0, 0, 0, &ot[buf]);
    func_8002F688(&ot[buf]);
    MoveImage(&area, 0x140, 0);
    DrawSync(0);
    GsClearOt(0, 0, &ot[buf]);
    func_8002F750(sd_main_sel_8007AE1C[buf]);
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 7; j++) {
            cx[i][j] = i == 0 ? 0 : i == 8 ? 0x140 : rand() % 40 + 20 + (i - 1) * 40;
            cy[i][j] = j == 0 ? 0 : j == 6 ? 0xF0 : rand() % 40 + 20 + (j - 1) * 40;
        }
    }
    for (n = 0; n < 48; n++) {
        y[n] = vy[n] = -(rand() % 16);
        r = rand() % 24;
        x[n] = vx[n] = n < 24 ? -r : r;
    }
    for (t = 1;; t++) {
        buf = GsGetActiveBuff();
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 6; j++) {
                n = i * 4 + j; /* (* 6 was meant: some pieces fly together) */
                q = (POLY_FT4 *)D_80058ACC;
                D_80058ACC = (u32 *)(q + 1);
                setlen(q, 9);
                setcode(q, 0x2C);
                q->r0 = q->g0 = q->b0 = 0x7F;
                left = (cx[i][j] < cx[i][j + 1] ? cx[i][j] : cx[i][j + 1]) / 64 * 64;
                q->tpage = GetTPage(2, 0, left + 0x140, 0);
                q->u0 = cx[i][j] - left;
                q->v0 = cy[i][j];
                q->u1 = cx[i + 1][j] - left;
                q->v1 = cy[i + 1][j];
                q->u2 = cx[i][j + 1] - left;
                q->v2 = cy[i][j + 1];
                q->u3 = cx[i + 1][j + 1] - left;
                q->v3 = cy[i + 1][j + 1];
                q->x0 = cx[i][j] + x[n] - 0xA0;
                q->y0 = cy[i][j] + y[n] - 0x78;
                q->x1 = cx[i + 1][j] + x[n] - 0xA0;
                q->y1 = cy[i + 1][j] + y[n] - 0x78;
                q->x2 = cx[i][j + 1] + x[n] - 0xA0;
                q->y2 = cy[i][j + 1] + y[n] - 0x78;
                q->x3 = cx[i + 1][j + 1] + x[n] - 0xA0;
                q->y3 = cy[i + 1][j + 1] + y[n] - 0x78;
                addPrim(&ot[buf].org[14], q);
            }
        }
        D_80058ACC = func_8005E7D4(ot, D_80058ACC, 7, at);
        D_80058ACC = func_8005C078(ot, D_80058ACC);
        func_8005C7D4(ot);
        at[1] += 4;
        if (at[1] == 0x78) {
            return;
        }
        for (n = 0; n < 48; n++) {
            vy[n] += (t / 4) * (t / 4) / 2;
            y[n] += vy[n];
            if (y[n] > 0x140) {
                y[n] = 0x140;
            }
            x[n] += vx[n];
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005B7D4);
#endif

#ifdef NON_MATCHING
/* Set the game up for the chosen item and word (1 left, 2 right) */
void func_8005BF1C(s16 item, s16 word) {
    switch (item) {
    case 0:
        g_Setup->mode = 0;
        if (word == 1) { /* from the first course */
            g_Setup->unk14 = 0;
        }
        break;
    case 1:
        g_Setup->mode = word == 1 ? 5 : 6;
        g_Setup->unk14 = word == 1 ? 10 : 13;
        break;
    case 2:
        g_Setup->mode = 7;
        g_Setup->unk14 = 14;
        break;
    case 3:
        if (word == 1) {
            g_Setup->mode = 2;
        } else if (word == 2) {
            g_Setup->mode = 3;
            g_Setup->sel[0].v[2] = 0;
            g_Setup->sel[0].v[3] = 0;
            g_Setup->sel[1].v[2] = 1;
            g_Setup->sel[1].v[3] = 1;
        } else {
            g_Setup->mode = 4;
        }
        g_Setup->unk14 = 0;
        break;
    case 4:
        g_Setup->unk14 = 15;
        g_Setup->mode = 8;
        break;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005BF1C);
#endif

#ifdef NON_MATCHING
/* The picture behind everything, in two halves */
void *func_8005C078(ShGsOT *ot, void *p) {
    p = _sprite(ot, p, 1, 0x340, 0, 0x300, 0x1FF, 0x40, 0, -0xA0, -0x78, 0xA0, 0xF0, 0);
    return _sprite(ot, p, 1, 0x380, 0, 0x300, 0x1FF, 0x60, 0, 0, -0x78, 0xA0, 0xF0, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C078);
#endif

#ifdef NON_MATCHING
/* Another picture behind everything, in two parts (not used) */
void *func_8005C308(ShGsOT *ot, void *p) {
    static const ModePic t[2] = {
        {1, 0, 0x3C0, 0, 0x300, 0x1FE, 0, 0, 0x77, 0xEF, -0xA0, -0x78, -0x28, 0x78},
        {1, 0, 0x340, 0, 0x300, 0x1FF, 0, 0, 0xC7, 0xEF, -0x28, -0x78, 0xA0, 0x78},
    };

    p = _pic(ot, p, &t[0], 0, 0, 0, 0x7F, 0, 15);
    return _pic(ot, p, &t[1], 0, 0, 0, 0x7F, 0, 15);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C308);
#endif

#include "ovl/shared/s_main_sel_8005BA2C.c"

#ifdef NON_MATCHING
/* The end of a frame: read the pads, show the picture, start the next one; tell the
   other side of the link cable the state */
void func_8005C7D4(ShGsOT *ot) {
    s32 buf = GsGetActiveBuff();

    s_main_sel_8005BE14();
    if (sd_main_sel_8007AE24 != 0) {
        FntFlush(-1);
    }
    DrawSync(0);
    VSync(sd_main_sel_8007CDA4);
    GsSwapDispBuff();
    GsSortClear(0, 0, 0, &ot[buf]);
    func_8002F688(&ot[buf]);
    buf = GsGetActiveBuff();
    GsClearOt(0, 0, &ot[buf]);
    func_8002F750(sd_main_sel_8007AE1C[buf]);
    if (D_800714BC != 0xFF) {
        if (D_8005AB5C == -1) {
            D_800714B8 = 0xFF;
            s_main_sel_80079CD4(0, g_Setup->sel[0].v, g_Setup->sel[1].v, 0xFF);
            func_8001BF08();
            return;
        }
        s_main_sel_80079CD4(0, g_Setup->sel[0].v, g_Setup->sel[1].v, D_800714B8);
        D_800714BC = s_main_sel_80079E38();
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C7D4);
#endif

#include "ovl/shared/s_main_sel_8005BE14.c"

extern s16 D_80071440, D_80071444, D_80071448, D_8007144C[8];
extern s16 D_80071468, D_8007146C, D_80071470, D_80071474[8];

#ifdef NON_MATCHING
/* Walking through the items in a certain order within 120 frames: returns the
   frames it took, 0 = not (yet). list: the last n items, last the newest */
static s32 _walked(s32 item, const s16 *order, s16 *time, s16 *last, s16 *n, s16 *list) {
    s32 hit = 0;
    s32 i;

    if (item == 3 && *n < 6) { /* both orders begin there */
        list[0] = item;
        *n = 1;
        *time = 0;
    } else {
        item &= 0xF;
        if (*last != item) {
            list[*n] = item;
            if (++*n >= 8) {
                *n = 0;
            }
        }
    }
    *last = item;
    ++*time;
    if (*n == 7) {
        for (i = 0; i < 7 && list[i] == order[i]; i++) {
        }
        if (i == 7) {
            hit = *time;
        }
    }
    if (*time > 120) {
        list[0] = item;
        *n = 1;
        *time = 0;
        *last = item;
        hit = 0;
    }
    return hit;
}
#endif

#ifdef NON_MATCHING
/* The walk that opens all courses */
s16 func_8005CA78(s16 state) {
    static const s16 order[7] = {3, 1, 2, 4, 5, 0, 3};

    return _walked(state, order, &D_80071440, &D_80071444, &D_80071448, D_8007144C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CA78);
#endif

extern s16 D_8007145C, D_80071460, D_80071464;

#ifdef NON_MATCHING
/* The buttons that open the hidden thing of unk22: six groups of two or three, each
   within 16 frames. reset: start over */
void func_8005CC60(s16 reset) {
    static const s16 want[6][3] = {{0x4000, 8, 0}, {0x1000, 8, 0}, {0x4000, 2, 0},
                                   {0x1000, 2, 0}, {0x1000, 0x1000, 8}, {0x4000, 0x4000, 2}};

    if (reset) {
        D_8007145C = 0;
        D_80071460 = 0;
        D_80071464 = 0;
    }
    if (g_Setup->unk22 != 0) {
        return;
    }
    if (sd_main_sel_8007CDAE != 0) {
        if (want[D_8007145C][D_80071460] & sd_main_sel_8007CDAE) {
            D_80071464 = 0;
            if (++D_80071460 == 3 || want[D_8007145C][D_80071460] == 0) {
                D_80071460 = 0;
                Sound_PlayPhraseOn(0x20000, 1);
                if (++D_8007145C == 6) {
                    Sound_PlayPhraseOn(0x20000, 1);
                    g_Setup->unk22 = 1;
                }
            }
        } else {
            D_80071460 = 0;
        }
    }
    if (++D_80071464 >= 16) {
        D_80071460 = 0;
        D_80071464 = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CC60);
#endif

#ifdef NON_MATCHING
/* The walk that opens the rest */
s16 func_8005CE90(s16 state) {
    static const s16 order[7] = {3, 0, 4, 5, 2, 1, 3};

    return _walked(state, order, &D_80071468, &D_8007146C, &D_80071470, D_80071474);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CE90);
#endif

extern s16 D_80071484;         /* presses so far */

#ifdef NON_MATCHING
/* Square four times in the opened free style sets unk28, a fifth time clears it */
void func_8005D078(s16 state) {
    if ((state & 0xF) == 3 && (state & 0x30)) {
        if (sd_main_sel_8007CDAE & 0x80) {
            D_80071484++;
        }
        if (D_80071484 == 4) {
            g_Setup->unk28 = 1;
            return;
        }
    } else {
        D_80071484 = 0;
    }
    g_Setup->unk28 = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D078);
#endif

#ifdef NON_MATCHING
/* Find the pictures of the six moving pictures in their file and load the first */
void func_8005D0FC(u32 *file) {
    static const struct { s16 first, count; } part[6] = {{1, 27}, {28, 27}, {90, 72}, {55, 35}, {162, 50}, {212, 3}};
    s32 i, k;

    for (i = 0; i < 6; i++) {
        for (k = 0; k < part[i].count; k++) {
            D_80071510[i][k] = file + file[part[i].first + k];
        }
        D_80071BD0[i] = part[i].count;
    }
    func_80064504(D_80071510[0][0], 0, 0, 0, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D0FC);
#endif

extern s16 D_800704E0;         /* the item of the last frame */
extern s16 D_800714C0;         /* place of the running name */

#ifdef NON_MATCHING
/* The words, the screen and the running name of the item. state 6: dark, 7: none
   chosen */
void *func_8005E560(ShGsOT *ot, void *p, s16 state) {
    static const char *const name[6] = {"COMPETITION", "BIG AIR", "HALF PIPE", "FREE STYLE", "BOARD PARK", "OPTIONS"};
    SVECTOR turn;
    s32 item = state & 0xF;
    s32 n = 0;
    s32 i;

    turn.vx = 0;
    turn.vy = 0;
    turn.vz = -0x15C;
    if (D_800704E0 != item) {
        D_800714C0 = 0xE4;
        D_800704E0 = item;
    }
    if (item < 6) {
        n = strlen(name[item]);
    }
    p = func_8005E85C(ot, p, state);
    p = func_8005F9C0(ot, p, state);
    p = func_80060B34(ot, p, state);
    p = func_80060F38(ot, p, state);
    p = func_80062110(ot, p);
    if (item < 6) {
        p = func_80063C58(ot, p, state);
    }
    for (i = 0; i < n; i++) {
        if (name[item][i] != ' ') {
            p = func_800638D8(ot, p, name[item][i] - 'A', -8, D_800714C0 + i * 0x18, &turn);
        }
    }
    D_800714C0 -= 2;
    if (D_800714C0 < 0xAA - n * 0x18) {
        D_800714C0 = 0xE4;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E560);
#endif

#ifdef NON_MATCHING
/* The bar below with the last two items, moved by at (0: not) */
void *func_8005E7D4(ShGsOT *ot, void *p, s16 state, s16 *at) {
    p = func_800630C0(ot, p, at);
    p = func_8006348C(ot, p, state, at);
    p = func_80062544(ot, p, state, at);
    return func_80062B00(ot, p, state, at);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E7D4);
#endif

extern s16 D_800714C4, D_800714C8, D_800714CC[2]; /* competition: last state, steps of the jumps */
extern s16 D_800714D0, D_800714D4, D_800714D8[2]; /* big air */
extern s16 D_800714DC, D_800714E0;                /* half pipe */
extern s16 D_800714E4, D_800714E8[2], D_800714EC; /* free style */
extern s16 D_800714F0, D_800714F4;                /* board park */
extern s16 D_800714F8, D_800714FC;                /* options */

#ifdef NON_MATCHING
static const s16 s_grow[7] = {0, 32, 48, 32, 20, 12, 8};

/* An item that has just been chosen jumps forward and stays a little larger */
static s32 _jump_item(s32 on, s32 was, s16 *step) {
    if (!on || !was) {
        *step = 0;
    } else if (++*step >= 7) {
        *step = 6;
    }
    return s_grow[*step];
}

/* The same for one of its words (bit 0x10 or 0x20); the other one shrinks back */
static s32 _jump_word(s32 item_step, s32 state, s32 was, s32 bit, s16 *step) {
    if (item_step == 0 || !(state & 0xF0)) {
        *step = 0;
    } else {
        if (state == was) {
            ++*step;
        } else {
            *step = (was & (bit ^ 0x30)) || !(was & 0xF0) ? 7 : 0;
        }
        if (*step >= 14) {
            *step = state & bit ? 13 : 0;
        }
        if (*step < 7) {
            *step = 0;
        }
    }
    return s_grow[*step % 7];
}

static s32 _dark(s32 state) {
    return (state & 0xF) == 6 ? 0x13 : 0x3F;
}

/* An item with two words: t its name and the words; the steps as above */
static void *_word_item(ShGsOT *ot, void *p, const ModePic *t, s32 item, s32 state, s16 *was, s16 *step, s16 *left,
                        s16 *right) {
    s32 on = (state & 0xF) == item;
    s32 front = item == 3 ? 6 : 7;
    s32 i, bit, grow;

    grow = _jump_item(on, (*was & 0xF) == item, step);
    p = _pic(ot, p, &t[0], 0, 0, grow, on ? 0x7F : _dark(state), !on,
             !on ? 13 : item == 3 && *step != 6 ? 6 : 10);
    for (i = 0; i < 2; i++) {
        bit = 0x10 << i;
        grow = _jump_word(*step, state, *was, bit, i == 0 ? left : right);
        if (on) {
            p = _pic(ot, p, &t[1 + i], 0, 0, grow, state & bit ? 0x7F : 0x3F, 0,
                     !(state & 0xF0) ? 11 : state & bit ? front : 8);
        } else {
            p = _pic(ot, p, &t[1 + i], 0, 0, grow, _dark(state), 1, 12);
        }
    }
    *was = state;
    return p;
}
#endif

#ifdef NON_MATCHING
/* Item 0, competition: from the start or from the memory card */
void *func_8005E85C(ShGsOT *ot, void *p, s16 state) {
    static const ModePic t[3] = {
        {0, 0, 0x280, 0, 0x300, 0x1C1, 0, 0, 0x97, 0x17, -0x80, -0x60, 0x18, -0x48},
        {0, 0, 0x200, 0x100, 0x310, 0x1C8, 0x70, 0xD0, 0xA7, 0xEF, 0x20, -0x5B, 0x58, -0x3B},
        {0, 0, 0x280, 0x100, 0x320, 0x1C8, 0x30, 0x70, 0x67, 0x8F, 0x51, -0x5B, 0x89, -0x3B},
    };

    return _word_item(ot, p, t, 0, state, &D_800714C4, &D_800714C8, &D_800714CC[0], &D_800714CC[1]);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E85C);
#endif

#ifdef NON_MATCHING
/* Item 1, big air: one jump or the contest */
void *func_8005F9C0(ShGsOT *ot, void *p, s16 state) {
    static const ModePic t[3] = {
        {0, 0, 0x240, 0x100, 0x300, 0x1C2, 0, 0x60, 0x57, 0x77, -0x80, -0x24, -0x28, -0xC},
        {0, 0, 0x280, 0, 0x340, 0x1C8, 0xB8, 0x90, 0xFF, 0xA7, -0xA, -0x1F, 0x3E, -7},
        {0, 0, 0x200, 0x100, 0x350, 0x1C8, 0xA8, 0xD0, 0xEF, 0xE7, 0x44, -0x1F, 0x8C, -7},
    };

    return _word_item(ot, p, t, 1, state, &D_800714D0, &D_800714D4, &D_800714D8[0], &D_800714D8[1]);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F9C0);
#endif

#ifdef NON_MATCHING
/* Item 2, half pipe */
void *func_80060B34(ShGsOT *ot, void *p, s16 state) {
    static const ModePic t = {0, 0, 0x200, 0, 0x300, 0x1C4, 0, 0xB0, 0x6F, 0xC7, -0x80, -6, -0x10, 0x12};
    s32 on = state == 2;
    s32 grow = _jump_item(on, D_800714DC == 2, &D_800714E0);

    D_800714DC = state;
    return _pic(ot, p, &t, 0, 0, grow, on ? 0x7F : _dark(state), !on, on ? 6 : 13);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060B34);
#endif

#ifdef NON_MATCHING
/* Item 3, free style: one player or two */
void *func_80060F38(ShGsOT *ot, void *p, s16 state) {
    static const ModePic t[3] = {
        {0, 0, 0x200, 0x100, 0x300, 0x1C3, 0, 0, 0x7F, 0x17, -0x80, -0x42, 0, -0x2A},
        {0, 0, 0x240, 0x100, 0x380, 0x1C8, 0xD0, 0x30, 0xE7, 0x41, 0x21, -0x3D, 0x39, -0x2B},
        {0, 0, 0x280, 0x100, 0x390, 0x1C8, 0, 0x70, 0x17, 0x81, 0x3B, -0x3D, 0x53, -0x2B},
    };

    return _word_item(ot, p, t, 3, state, &D_800714E4, &D_800714E8[0], &D_800714E8[1], &D_800714EC);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060F38);
#endif

#ifdef NON_MATCHING
/* The wall behind the words: small tiles, and one large picture around the screen */
void *func_80062110(ShGsOT *ot, void *p) {
    static const ModePic tile = {0, 0, 0x240, 0, 0x360, 0x1C9, 0xC0, 0, 0xFF, 0x2F, -0xA0, -0x78, -0x60, -0x48};
    static const ModePic frame = {0, 0, 0x240, 0, 0x3C0, 0x1C9, 0, 0xA0, 0xBF, 0xFF, -0x60, -0x18, 0x60, 0x48};
    s32 shade = D_80082C7E != 0 ? 0x13 : 0x3F;
    s32 i, j;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 5; i++) {
            if (j < 2 || i == 0 || i == 4) {
                p = _pic(ot, p, &tile, i * 0x40, j * 0x30, 0, shade, 0, 14);
            }
        }
    }
    return _pic(ot, p, &frame, 0, 0, 0, shade, 0, 14);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80062110);
#endif

#ifdef NON_MATCHING
/* Item 4, board park: the sign and the word, which jumps */
void *func_80062544(ShGsOT *ot, void *p, s16 state, s16 *at) {
    static const ModePic t[2] = {
        {0, 0, 0x280, 0, 0x3C0, 0x1C8, 0, 0xB8, 0x50, 0xF8, -0x8F, 0x19, -0x3F, 0x59},
        {0, 0, 0x280, 0, 0x3D0, 0x1C8, 0x50, 0xB8, 0x9F, 0xF7, -0x8F, 0x17, -0x3F, 0x57},
    };
    s32 x = at ? at[0] : 0;
    s32 y = at ? at[1] : 0;
    s32 on = state == 4;
    s32 grow = _jump_item(on, D_800714F0 == 4, &D_800714F4);

    D_800714F0 = state;
    p = _pic(ot, p, &t[0], x, y, 0, on ? 0x7F : _dark(state), !on, 8);
    return _pic(ot, p, &t[1], x, y, grow, on ? 0x7F : _dark(state), !on, 7);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80062544);
#endif

#ifdef NON_MATCHING
/* Item 5, options: the sign and the word, which jumps */
void *func_80062B00(ShGsOT *ot, void *p, s16 state, s16 *at) {
    static const ModePic t[2] = {
        {0, 0, 0x280, 0x100, 0x3A0, 0x1C8, 0xC0, 0x50, 0xFF, 0x8F, 0x49, 0x19, 0x89, 0x59},
        {0, 0, 0x280, 0x100, 0x3B0, 0x1C8, 0x68, 0x70, 0xA7, 0x8F, 0x51, 0x21, 0x91, 0x41},
    };
    s32 x = at ? at[0] : 0;
    s32 y = at ? at[1] : 0;
    s32 on = state == 5;
    s32 grow = _jump_item(on, D_800714F8 == 5, &D_800714FC);

    D_800714F8 = state;
    p = _pic(ot, p, &t[0], x, y, 0, on ? 0x7F : _dark(state), !on, 8);
    return _pic(ot, p, &t[1], x, y, grow, on ? 0x7F : _dark(state), !on, 7);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80062B00);
#endif

#ifdef NON_MATCHING
/* The bar below, in three parts */
void *func_800630C0(ShGsOT *ot, void *p, s16 *at) {
    static const ModePic t[3] = {
        {1, 0, 0x280, 0x100, 0x300, 0x1C5, 0, 0x90, 0x7F, 0xFF, -0xA0, 8, -0x20, 0x78},
        {1, 0, 0x200, 0x100, 0x300, 0x1C6, 0, 0x60, 0x7F, 0xCF, -0x20, 8, 0x60, 0x78},
        {1, 0, 0x280, 0x100, 0x300, 0x1C7, 0, 0, 0x3F, 0x6F, 0x60, 8, 0xA0, 0x78},
    };
    s32 i;

    for (i = 0; i < 3; i++) {
        p = _pic(ot, p, &t[i], at ? at[0] : 0, at ? at[1] : 0, 0, D_80082C7E != 0 ? 0x13 : 0x3F, 0, 9);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800630C0);
#endif

#ifdef NON_MATCHING
/* Two pictures in the middle of the bar; solid only in state 7 */
void *func_8006348C(ShGsOT *ot, void *p, s16 state, s16 *at) {
    static const ModePic t[2] = {
        {1, 3, 0x240, 0x100, 0x300, 0x1CA, 0x18, 0, 0x68, 0x50, -0x1A, 0x11, 0x36, 0x61},
        {0, 0, 0x200, 0x100, 0x3F0, 0x1C8, 0x40, 0xD0, 0x6F, 0xFF, -0x49, 0x24, -0x19, 0x54},
    };
    s32 x = at ? at[0] : 0;
    s32 y = at ? at[1] : 0;
    s32 shade = D_80082C7E != 0 ? 0x13 : 0x3F;

    p = _pic(ot, p, &t[0], x, y, 0, shade, state != 7, 7);
    return _pic(ot, p, &t[1], x, y, 0, shade, state != 7, 8);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006348C);
#endif

#ifdef NON_MATCHING
/* A large letter (0 = A) at (x, y), the whole line turned around the top left corner */
void *func_800638D8(ShGsOT *ot, void *p, s16 letter, s16 x, s16 y, SVECTOR *turn) {
    POLY_FT4 *q = p;
    MATRIX m;
    SVECTOR at, to[4];
    s32 u = letter % 10 * 0x18;
    s32 v = letter / 10 * 0x18;
    s32 i;

    RotMatrix(turn, &m);
    for (i = 0; i < 4; i++) {
        at.vx = x + (i & 1 ? 0x18 : 0);
        at.vy = y + (i & 2 ? 0x18 : 0);
        at.vz = 0;
        ApplyMatrixSV(&m, &at, &to[i]);
    }
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x2C0, 0x100);
    q->clut = GetClut(0x3D0, 0x1C9);
    q->r0 = q->g0 = q->b0 = D_80082C7E != 0 ? 0x3F : 0x7F;
    q->u0 = q->u2 = u;
    q->u1 = q->u3 = u + 0x17;
    q->v0 = q->v1 = v;
    q->v2 = q->v3 = v + 0x17;
    q->x0 = to[0].vx - 0xA0;
    q->y0 = to[0].vy - 0x78;
    q->x1 = to[1].vx - 0xA0;
    q->y1 = to[1].vy - 0x78;
    q->x2 = to[2].vx - 0xA0;
    q->y2 = to[2].vy - 0x78;
    q->x3 = to[3].vx - 0xA0;
    q->y3 = to[3].vy - 0x78;
    addPrim(&ot[GsGetActiveBuff()].org[15], q);
    return q + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800638D8);
#endif

extern s16 D_80071500, D_80071504; /* frames a picture has been shown, its number */
extern s16 D_80071508;             /* the item it belongs to */

#ifdef NON_MATCHING
/* The screen with the moving pictures of the item, now and then with snow */
void *func_80063C58(ShGsOT *ot, void *p, s16 state) {
    s32 item = state & 0xF;
    s32 i;

    if (D_80071508 != item) {
        D_80071500 = 0;
        D_80071504 = 0;
        D_80071508 = item;
        func_80064504(D_80071510[item][0], 0, 0, 0, 0);
    }
    if (++D_80071500 >= 3) {
        D_80071500 = 0;
        if (++D_80071504 >= D_80071BD0[item]) {
            D_80071504 = 0;
        }
        func_80064504(D_80071510[item][D_80071504], 0, 0, 0, 0);
    }
    if (rand() % 15 == 0) {
        p = func_80063FC4(ot, p);
    }
    for (i = 0; i < 3; i++) {
        p = func_800641F0(ot, p, i, state);
    }
    return _sprite(ot, p, 0, 0x280, 0x100, 0x300, 0x1C9, 0x80, 0, -0x1C, 0xC, 0x50, 0x50, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80063C58);
#endif

#ifdef NON_MATCHING
/* Snow on the screen */
void *func_80063FC4(ShGsOT *ot, void *p) {
    func_80064504(D_80071510[5][rand() % 3], 0x2C0, 0x160, 0x340, 0x1CB);
    return _sprite(ot, p, 0, 0x2C0, 0x100, 0x340, 0x1CB, 0, 0x60, -0x1C, 0xC, 0x50, 0x50, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80063FC4);
#endif

#ifdef NON_MATCHING
/* Line n on the screen: what else can be had there with a button held */
void *func_800641F0(ShGsOT *ot, void *p, s16 n, s16 state) {
    static const s16 v[3] = {0x60, 0x78, 0x90};
    static const s16 y[3] = {0x1A, 0x2B, 0x3C};
    s32 item = state & 0xF;
    s32 on = n == 0 ? item == 0 && g_Setup->unk3E != 0 : n == 1 && (item == 0 || item == 3) && g_Setup->unk3C != 0;

    if (!on) {
        return p;
    }
    return _sprite(ot, p, 0, 0x2C0, 0x100, 0x320, 0x1CB, 0x50, v[n], -0x1C, y[n], 0x50, 0x18, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800641F0);
#endif

#ifdef NON_MATCHING
/* Load a TIM picture; its places are used where x, y (picture) or cx, cy (palette)
   are 0 */
void func_80064504(u32 *tim, s16 x, s16 y, s16 cx, s16 cy) {
    u32 *s = tim + 2;
    RECT r;

    if (tim[1] & 8) {
        r = *(RECT *)(s + 1);
        if (cx != 0 || cy != 0) {
            r.x = cx;
            r.y = cy;
        }
        LoadImage(&r, (u_long *)(s + 3));
        s += 3 + r.w * r.h / 2;
    }
    r = *(RECT *)(s + 1);
    if (x != 0 || y != 0) {
        r.x = x;
        r.y = y;
    }
    if (r.w > 0 && r.h > 0) {
        LoadImage(&r, (u_long *)(s + 3));
    }
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064504);
#endif

#ifdef NON_MATCHING
/* The options over the dark menu: 0 sound, 1 back to the menu, 2 records, 3 name,
   4 saving without asking, 5 the demonstrations. Returns 2, 3 for 1 and 5, else 0, 1 */
s16 func_80064668(ShGsOT *ot) {
    s16 card = 0;
    s16 sel = 0;
    s32 ret = 0;
    s32 after_movie = 0;

    D_80082C7E = 1;
    for (;;) {
        if (card != 0) {
            D_80058ACC = func_80067878(ot, D_80058ACC, &card);
        }
        D_80058ACC = func_800648B4(ot, D_80058ACC, sel);
        D_80058ACC = func_8006717C(ot, D_80058ACC, &g_Setup->unk2C, 0);
        func_8005C7D4(ot);
        if (card == -1) {
            break;
        }
        if (card != 0) {
            continue;
        }
        if (after_movie) {
            after_movie = 0;
            continue;
        }
        if ((sd_main_sel_8007CDB0 & 0x100) && g_Setup->unk3C != 0) { /* select on pad 2 */
            s_mode_sel_800681B0(2);
            Music_Play(2, 2);
            after_movie = 1;
            continue;
        }
        if (ret != 0) {
            break;
        }
        sel = func_80065BD4(sel);
        if (sel & 0x4000) {
            if (D_80047D10 == 0) {
                break;
            }
            card = 2;
            ret = 1;
            continue;
        }
        if (!(sel & 0x8000)) {
            continue;
        }
        sel &= 0xF;
        switch (sel) {
        case 0:
            func_80065D70(ot);
            break;
        case 1:
            if (D_80047D10 != 0) {
                card = 2;
            }
            ret = 2;
            break;
        case 2:
            func_80066018(ot);
            break;
        case 3:
            func_80066208(ot);
            break;
        case 4:
            if (D_80047D10 != 0) {
                card = 0;
                func_80018264();
            } else {
                card = 1;
            }
            break;
        case 5:
            ret = 3;
            break;
        }
    }
    D_80082C7E = 0;
    return ret;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064668);
#endif

#ifdef NON_MATCHING
/* The pictures of the options */
void *func_800648B4(ShGsOT *ot, void *p, s16 sel) {
    p = s_main_sel_8006917C(ot, p);
    p = func_80064B04(ot, p, sel);
    p = func_80065094(ot, p, sel);
    p = func_800652E0(ot, p, sel);
    p = func_80065530(ot, p, sel);
    return s_main_sel_8005EE0C(ot, p, sel);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800648B4);
#endif

#include "ovl/shared/s_main_sel_8006917C.c"

#include "ovl/shared/func_80064B04__mode_sel.c"

#ifdef NON_MATCHING
/* A title like those below (not used) */
void *func_80064E3C(ShGsOT *ot, void *p, s16 sel) {
    static const ModePic t[2] = {
        {0, 0, 0x280, 0, 0x340, 0x1C9, 0xB8, 0x78, 0xF8, 0x90, 0x10, 0x28, 0x50, 0x40},
        {0, 0, 0x280, 0, 0x340, 0x1C9, 0xB8, 0x78, 0xF8, 0x90, -0x90, -0x68, -0x50, -0x50},
    };

    return _pic(ot, p, &t[sel == 6], 0, 0, 0, sel == 5 || sel == 6 ? 0x7F : 0x3F, 0, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064E3C);
#endif

#ifdef NON_MATCHING
/* Option 0, sound; in state 6 at the top as the title */
void *func_80065094(ShGsOT *ot, void *p, s16 sel) {
    static const ModePic t[2] = {
        {0, 0, 0x280, 0, 0x320, 0x1C9, 0x50, 0x78, 0xB8, 0x90, -0x80, -0x3C, -0x18, -0x24},
        {0, 0, 0x280, 0, 0x320, 0x1C9, 0x50, 0x78, 0xB8, 0x90, -0x90, -0x68, -0x28, -0x50},
    };

    return _pic(ot, p, &t[sel == 6], 0, 0, 0, sel == 0 || sel == 6 ? 0x7F : 0x26, 0, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80065094);
#endif

#ifdef NON_MATCHING
/* Option 1 */
void *func_800652E0(ShGsOT *ot, void *p, s16 sel) {
    static const ModePic t[2] = {
        {0, 0, 0x280, 0, 0x350, 0x1C9, 0x50, 0x60, 0xB8, 0x78, 0x10, -0x3C, 0x78, -0x24},
        {0, 0, 0x280, 0, 0x350, 0x1C9, 0x50, 0x60, 0xB8, 0x78, -0x90, -0x68, -0x28, -0x50},
    };

    return _pic(ot, p, &t[sel == 6], 0, 0, 0, sel == 1 || sel == 6 ? 0x7F : 0x26, 0, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800652E0);
#endif

#ifdef NON_MATCHING
/* Option 2, records */
void *func_80065530(ShGsOT *ot, void *p, s16 sel) {
    static const ModePic t[2] = {
        {0, 0, 0x280, 0, 0x330, 0x1C9, 0xB8, 0x60, 0xFF, 0x77, -0x80, -0xA, -0x38, 0xE},
        {0, 0, 0x280, 0, 0x330, 0x1C9, 0xB8, 0x60, 0xFF, 0x77, -0x90, -0x68, -0x48, -0x50},
    };

    return _pic(ot, p, &t[sel == 6], 0, 0, 0, sel == 2 || sel == 6 ? 0x7F : 0x26, 0, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80065530);
#endif

#include "ovl/shared/s_main_sel_8005EE0C.c"

#include "ovl/shared/func_80065978.c"

#ifdef NON_MATCHING
/* A frame's buttons in the options, two beside each other, five in all. Returns the
   new one, | 0x8000 chosen, | 0x4000 back */
s16 func_80065BD4(s16 sel) {
    s32 press = sd_main_sel_8007CDAE;
    s32 n = sel;

    if (press & 0x40) {
        Sound_PlayEffect(4, 0x7F);
        return sel | 0x8000;
    }
    if (press & 0x1000) {
        n = sel - 2;
        if (n < 0) {
            n = sel + 4 == 5 ? 3 : sel + 4;
        }
    } else if (press & 0x4000) {
        n = sel + 2;
        if (n >= 5) {
            n = sel - 4 < 0 ? 1 : sel - 4;
        }
    } else if (press & 0xA000) {
        n = sel ^ 1;
        if (n == 5) {
            n = 4;
        }
    } else if (press & 0x30) {
        Sound_PlayEffect(5, 0x7F);
        return sel | 0x4000;
    } else {
        return sel;
    }
    Sound_PlayEffect(0, 0x7F);
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80065BD4);
#endif

#ifdef NON_MATCHING
/* The three volumes. A sound is heard when the button is let go */
void func_80065D70(ShGsOT *ot) {
    s16 value[3];
    s32 sel = 0;
    s32 was = 0;
    s32 move;

    value[0] = g_MusicVolume;
    value[1] = g_PhraseVolume;
    value[2] = g_EffectVolume;
    for (;;) {
        D_80058ACC = func_80065094(ot, D_80058ACC, 6);
        D_80058ACC = func_800665D0(ot, D_80058ACC, sel);
        D_80058ACC = func_80066B4C(ot, D_80058ACC, value, sel);
        D_80058ACC = func_800672D0(ot, D_80058ACC, "Exit", 0x9C, 0xC0);
        D_80058ACC = s_main_sel_8007438C(ot, D_80058ACC, 0x84, 0xBE, 0x40);
        func_8005C7D4(ot);
        Sound_SetVolumes(value[2], value[1], value[0]);
        move = (sd_main_sel_8007CDA6 & 0xA000) != 0;
        if (!move && was) {
            if (sel == 1) {
                Sound_PlayPhraseOn(0x20000, 1);
            } else if (sel == 2) {
                Sound_PlayEffect(4, 0x7F);
            }
        }
        was = move;
        if (sd_main_sel_8007CDAE & 0x40) {
            Sound_PlayEffect(4, 0x7F);
            return;
        }
        if (sd_main_sel_8007CDAA & 0x2000) {
            if (value[sel] < 0xFF) {
                value[sel]++;
            }
        } else if (sd_main_sel_8007CDAA & 0x8000) {
            if (value[sel] > 0) {
                value[sel]--;
            }
        } else if (sd_main_sel_8007CDAE & 0x1000) {
            if (sel > 0) {
                sel--;
                Sound_PlayEffect(0, 0x7F);
            }
        } else if (sd_main_sel_8007CDAE & 0x4000) {
            if (sel < 2) {
                sel++;
                Sound_PlayEffect(0, 0x7F);
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80065D70);
#endif

#ifdef NON_MATCHING
/* The records: of the courses, the half pipe, the jumps and the board park */
void func_80066018(ShGsOT *ot) {
    s32 sel = 0;
    s32 back = 0; /* just came out of one */

    for (;;) {
        D_80058ACC = func_80065530(ot, D_80058ACC, 6);
        D_80058ACC = s_main_sel_8006E608(ot, D_80058ACC, sel);
        func_8005C7D4(ot);
        if (back) {
            back = 0;
            continue;
        }
        if (sd_main_sel_8007CDAE & 0x40) {
            Sound_PlayEffect(4, 0x7F);
            switch (sel) {
            case 0: func_80068B2C(0, 0, 0, 0); break;
            case 1: func_8006CD48(-1); break;
            case 2: func_8006B7DC(10, -1); break;
            case 3: s_hp_8008836C(-1); break;
            }
            Sound_PlayEffect(5, 0x7F);
            back = 1;
            continue;
        }
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F);
            return;
        }
        if ((sd_main_sel_8007CDAE & 0x1000) && sel > 0) {
            sel--;
            Sound_PlayEffect(0, 0x7F);
        }
        if ((sd_main_sel_8007CDAE & 0x4000) && sel < 3) {
            sel++;
            Sound_PlayEffect(0, 0x7F);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80066018);
#endif

extern char *D_800704E4;       /* the 47 letters of a name; the last is '?' (none) */

#ifdef NON_MATCHING
/* Type in the name, four letters ('?' = none; a typed '?' is kept as '@') */
void func_80066208(ShGsOT *ot) {
    u8 *name = &g_Setup->unk2C;
    u8 text[4];
    s16 no[4];
    s32 pos = 1;
    s32 i, k;

    for (i = 0; i < 4; i++) {
        no[i] = 0x2E;
        text[i] = '?';
        if (name[0] != 0) {
            text[i] = name[i] == '@' ? '?' : name[i];
            for (k = 0; k < 0x30; k++) {
                if (text[i] == (u8)D_800704E4[k]) {
                    no[i] = k;
                    break;
                }
            }
        }
    }
    for (;;) {
        D_80058ACC = func_800648B4(ot, D_80058ACC, 5);
        D_80058ACC = func_8006717C(ot, D_80058ACC, text, pos);
        func_8005C7D4(ot);
        if (sd_main_sel_8007CDAE & 0x40) {
            Sound_PlayEffect(4, 0x7F);
            if (++pos > 4) {
                for (i = 0; i < 4 && text[i] == '?'; i++) {
                }
                k = i == 4; /* no letter at all: no name */
                for (i = 0; i < 4; i++) {
                    name[i] = k ? 0 : text[i] == '?' ? '@' : text[i];
                }
                return;
            }
        }
        if (sd_main_sel_8007CDAA & 0x8000) {
            Sound_PlayEffect(1, 0x7F);
            if (--no[pos - 1] < 0) {
                no[pos - 1] = 0x2E;
            }
        }
        if (sd_main_sel_8007CDAA & 0x2000) {
            Sound_PlayEffect(1, 0x7F);
            if (++no[pos - 1] >= 0x2F) {
                no[pos - 1] = 0;
            }
        }
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F);
            if (--pos <= 0) {
                return;
            }
        }
        for (i = 0; i < 4; i++) {
            text[i] = D_800704E4[no[i]];
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80066208);
#endif

#ifdef NON_MATCHING
/* The names of the three volumes and the frames of their bars */
void *func_800665D0(ShGsOT *ot, void *p, s16 sel) {
    static const ModePic t[3] = {
        {0, 0, 0x280, 0x100, 0x3E0, 0x1C8, 0xD0, 0x10, 0xEF, 0x1F, -0x80, -0x3C, -0x60, -0x2C},
        {0, 0, 0x280, 0x100, 0x3E0, 0x1C8, 0xD0, 0, 0xFF, 0xF, -0x80, -0x1E, -0x50, -0xE},
        {0, 0, 0x280, 0x100, 0x3E0, 0x1C8, 0xD0, 0x20, 0xEF, 0x2F, -0x80, 0, -0x60, 0x10},
    };
    static const ModePic bar = {0, 0, 0x280, 0x100, 0x3E0, 0x1C8, 0x80, 0x50, 0xB8, 0x60, -0x48, -0x3C, -0x10, -0x2C};
    s32 i;

    for (i = 0; i < 3; i++) {
        p = _pic(ot, p, &t[i], 0, 0, 0, i == sel ? 0x7F : 0x3F, 0, 1);
        p = _pic(ot, p, &bar, 0, i * 0x1E, 0, i == sel ? 0x7F : 0x3F, 0, 1);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800665D0);
#endif

#ifdef NON_MATCHING
/* The three volumes as numbers and bars */
void *func_80066B4C(ShGsOT *ot, void *p, s16 *value, s16 sel) {
    char text[8];
    POLY_F4 *q;
    s32 i;

    for (i = 0; i < 3; i++) {
        sprintf(text, "%3d", value[i]);
        q = func_80065978(ot, p, text, 0x104, i * 0x1E + 0x3E, i == sel);
        setlen(q, 5);
        setcode(q, 0x28);
        q->r0 = q->g0 = i == sel ? 0xC0 : 0x40;
        q->b0 = 0;
        q->x0 = q->x2 = -10;
        q->x1 = q->x3 = value[i] * 100 / 255 - 10;
        q->y0 = q->y1 = i * 0x1E - 0x3A;
        q->y2 = q->y3 = i * 0x1E - 0x2E;
        addPrim(&ot[GsGetActiveBuff()].org[1], q);
        p = q + 1;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80066B4C);
#endif

#include "ovl/shared/s_main_sel_8006E608.c"

#ifdef NON_MATCHING
/* The name, letter pos (1 to 4, 0 none) bright */
void *func_8006717C(ShGsOT *ot, void *p, u8 *name, s16 pos) {
    char text[2];
    s32 i;

    text[1] = 0;
    for (i = 0; i < 4; i++) {
        text[0] = name[0] == 0 || name[i] == '@' ? '?' : name[i];
        p = func_80065978(ot, p, text, i * 0x12 + 0xE0, 0x8A, name[0] != 0 && i == pos - 1);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006717C);
#endif

#ifdef NON_MATCHING
/* Write text in the small letters at (x, y) from the top left of the screen */
void *func_800672D0(ShGsOT *ot, void *p, char *text, u16 x, u16 y) {
    s32 buf = GsGetActiveBuff();
    s32 n = strlen(text);
    SPRT *s = p;
    DR_TPAGE *d;
    s32 i, c;

    for (i = 0; i < n; i++) {
        c = (u8)text[i] - 0x20;
        if (c == 0) {
            continue;
        }
        setlen(s, 4);
        setcode(s, 0x64);
        s->r0 = s->g0 = s->b0 = 0x80;
        s->clut = GetClut(0x3E0, 0x1CC);
        s->u0 = c % 16 * 8;
        s->v0 = c / 16 * 12 + 0x30;
        s->x0 = x - 0xA0 + i * 8;
        s->y0 = y - 0x78;
        s->w = 8;
        s->h = 12;
        addPrim(&ot[buf].org[1], s);
        s++;
    }
    d = (DR_TPAGE *)s;
    setlen(d, 1);
    d->code[0] = 0xE1000000 | (GetTPage(0, 0, 0x200, 0) & (GetGraphType() == 1 || GetGraphType() == 2 ? 0x27FF : 0x9FF));
    addPrim(&ot[buf].org[1], d);
    return d + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800672D0);
#endif

#include "ovl/shared/s_main_sel_8007438C.c"

extern s32 func_80017DE8(void);
extern s32 func_80018230(void);
extern s32 func_80018678(void);
extern s32 func_80018808(void);
extern s32 func_80019428(void);
extern s16 D_80071BE0;         /* frames "save successful" has been on the screen */
extern s16 D_80071BE4;         /* what is being done */
extern s16 D_80071BE8;         /* frames the box has been opening (up to 5) */
extern s16 D_80071BEC;         /* frames the message has been readable */

#ifdef NON_MATCHING
/* The memory card: the message in an opening box, and what is to be done. Start it
   with *state 1 save, 2 save if something has changed, 5 load; it ends with 0, -1
   loaded. D_80071BE4: 1 look at the card, 2 and 7 save, 3 format?, 4 format, 5 load,
   6 no data, 8 write over?, 9 not saved, 10 saved; -1 no card, -2 not formatted,
   -3 full, -4 and -6 error, -7 another card */
void *func_80067878(ShGsOT *ot, void *p, s16 *state) {
    /* ask: 1 OK / CANCEL, 2 any button */
    static const struct { char *text; s32 ask; } message[18] = {
        /* -7 */ {"    Memory Card has been changed   ", 2},
        /* -6 */ {"            Card error!            ", 2},
        /* -5 */ {0, 0},
        /* -4 */ {"            Card error!            ", 2},
        /* -3 */ {"Not enough Memory blocks available.", 2},
        /* -2 */ {"   Memory Card is not formatted.   ", 2},
        /* -1 */ {"      No Memory Card detected.     ", 2},
        {0, 0},
        /* 1 */ {"        Checking Memory Card.      ", 0},
        /* 2 */ {"            Now saving!            ", 0},
        /* 3 */ {"       Do you wish to format?      ", 1},
        /* 4 */ {"          Now formatting!          ", 0},
        /* 5 */ {"            Now loading!           ", 0},
        /* 6 */ {"              No data!             ", 2},
        /* 7 */ {"            Now saving!            ", 0},
        /* 8 */ {"           Overwrite OK?           ", 1},
        /* 9 */ {"           Did not save!           ", 2},
        /* 10 */ {"         Save Successful!          ", 0},
    };
    s32 press = sd_main_sel_8007CDAE;
    POLY_F4 *q;
    s32 n, w, h;

    if (*state == 2 || *state == 5) {
        if (*state == 2 && func_80045300(&D_80082C48, &g_Setup->unk2C, 26) == 0
            && func_80045300(&D_80082C68, &g_CdVolume, 4) == 0) {
            *state = 0;
            return p;
        }
        D_80071BE4 = *state;
        D_80071BE8 = 0;
        *state = 1;
    } else if (D_80071BE4 == 0) {
        D_80071BE8 = 0;
        D_80071BE4 = 1;
    }

    if (D_80071BE8 < 5) {
        D_80071BE8++;
        D_80071BEC = 0;
    } else {
        n = D_80071BE4 + 7;
        if (n >= 0 && n < 18 && message[n].text) {
            p = func_800672D0(ot, p, message[n].text, 0x14, 0x6B);
            if (message[n].ask == 1) {
                p = func_800672D0(ot, p, "   OK    CANCEL", 0x54, 0x79);
                p = s_main_sel_8007438C(ot, p, 0x84, 0x77, 0x40);
                p = s_main_sel_8007438C(ot, p, 0xD4, 0x77, 0x30);
            } else if (message[n].ask == 2) {
                p = func_800672D0(ot, p, "Hit any Button.", 0x64, 0x79);
            }
        }
        D_80071BEC++;
    }
    q = p;
    setlen(q, 5);
    setcode(q, 0x2A);
    q->r0 = 0x85;
    q->g0 = 0xBF;
    q->b0 = 0xDD;
    w = D_80071BE8 * 30;
    h = D_80071BE8 * 3;
    q->x0 = q->x2 = -w;
    q->x1 = q->x3 = w;
    q->y0 = q->y1 = -h;
    q->y2 = q->y3 = h;
    addPrim(&ot[GsGetActiveBuff()].org[1], q);
    p = q + 1;

    if (D_80071BEC >= 5) {
        switch (D_80071BE4) {
        case 1:
            D_80071BE4 = func_80018678();
            if (D_80071BE4 == 1) {
                D_80071BE4 = 8;
            } else if (D_80071BE4 == 0) {
                D_80071BE4 = 7;
            }
            D_80071BEC = 0;
            *state = 1;
            break;
        case 2:
        case 7:
            D_80071BE4 = D_80071BE4 == 2 ? func_80018808() : func_80018230();
            if (D_80071BE4 == 0) {
                D_80071BE4 = 10;
                D_80071BE0 = 0;
            }
            D_80071BEC = 0;
            *state = 1;
            break;
        case 4:
            D_80071BE4 = func_80017DE8();
            if (D_80071BE4 == 0) {
                D_80071BE4 = 7;
            }
            D_80071BEC = 0;
            *state = 1;
            break;
        case 5:
            D_80071BE4 = func_80019428();
            if (D_80071BE4 == 1) {
                *state = -1;
                break;
            }
            if (D_80071BE4 != -1) {
                D_80071BE4 = 6;
            }
            D_80071BEC = 0;
            *state = 1;
            break;
        case 3:
        case 8:
            if (press & 0x40) {
                D_80071BE4 = D_80071BE4 == 3 ? 4 : 7;
                D_80071BEC = 0;
                *state = 1;
            } else if (press & 0x30) {
                D_80071BE4 = 0;
                *state = 0;
            }
            break;
        case 10:
            *state = ++D_80071BE0 >= 31 ? 0 : 1;
            break;
        case -7:
        case -2:
            if (press != 0) {
                D_80071BEC = 0;
                D_80071BE4 = D_80071BE4 == -7 ? 9 : 3;
            }
            *state = 1;
            break;
        case -6:
        case -4:
        case -3:
        case -1:
        case 6:
        case 9:
            if (press != 0) {
                D_80071BE4 = 0;
                *state = 0;
            }
            break;
        }
    }
    if (*state == 0 || *state == -1) {
        D_80082C48 = *(ModeSaved *)&g_Setup->unk2C;
        *(u32 *)&D_80082C68 = *(u32 *)&g_CdVolume;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80067878);
#endif

extern s16 D_80071BF0;

#ifdef NON_MATCHING
/* "Press X Button", blinking */
void *func_80068140(ShGsOT *ot, void *p) {
    if (++D_80071BF0 < 21) {
        return func_800672D0(ot, p, "Press X Button or Start Button", 0x28, 0xB0);
    }
    if (D_80071BF0 >= 41) {
        D_80071BF0 = 0;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068140);
#endif

#include "ovl/shared/s_mode_sel_800681B0.c"

#include "ovl/shared/Movie_Play.c"

#include "ovl/shared/s_mode_sel_800685A8.c"

#include "ovl/shared/s_mode_sel_8006864C.c"

#include "ovl/shared/s_mode_sel_80068708.c"

#include "ovl/shared/s_mode_sel_80068788.c"

#include "ovl/shared/s_mode_sel_800688FC.c"

#include "ovl/shared/s_mode_sel_8006898C.c"

#include "ovl/shared/s_mode_sel_80068AB4.c"

typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} ModeBuffer;
typedef struct { TexCell c[2]; } ModeArrows;
extern TexCell D_8006FFF0;     /* "records" */
extern S800896C0_F sd_comb_80099A2C;  /* font cells */
extern ModeArrows D_80070008;  /* arrows left and right */
extern TexCell D_80070140;
extern S800896C0_F sd_omt_80093440;
extern ModeArrows D_80070158;
extern TexCell sd_main_sel_8007AB08;
extern char *D_80047DC4[];     /* the names of the courses */
extern char *D_80047DEC[];     /* and of the jumps */
extern s16 D_8004534C;         /* the display buffer in use */
extern u16 D_80047DC0;         /* frames */
extern void func_80012868();
extern void *func_80012950();
extern void *func_80012B6C();
extern void *func_80012C30();
extern u32 func_8001B320(s32 port, u8 *info);
void *s_comb_80089C40(u_long *ot, void *p, s32 sel, s32 a3, s32 t, s32 a5, s32 x, s32 y);
extern void *s_comb_80089EB0();
extern void *s_comb_8008A50C();
extern void *s_comb_8008AB98();
void *s_comb_8008B9DC(u32 *ot, void *p, s32 x, s32 y, s32 w);
void *s_hp_800885D8(u_long *ot, void *p, s32 x, s32 y, s32 sel, s32 glow);
void *s_omt_800862C4(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 sel, s32 glow);

#ifdef NON_MATCHING
/* Show a records screen until it sets *state below 0. Twelve colours of the palette
   at (0x330, 0x1D0) go round */
static void _records(void *(*screen)(u_long *, void *, s32, s32 *, s32, s32), s32 *st, s32 *state) {
    ModeBuffer db[2];
    u_long ot[2][3];
    u16 clut[16], turned[16];
    RECT area;
    ModeBuffer *d;
    s32 buf, i;
    s32 hold = -1;
    s32 was;

    area.x = 0x330;
    area.y = 0x1D0;
    area.w = 0x10;
    area.h = 1;
    StoreImage(&area, (u_long *)clut);
    func_80012868(db, 0x4000);
    db[0].ot = ot[0];
    db[1].ot = ot[1];
    buf = D_8004534C;
    while (*state >= 0) {
        was = hold;
        hold = func_8001B320(0, 0);
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        /* (the original puts this load in the drawing list) */
        for (i = 0; i < 16; i++) {
            turned[i] = i == 0 ? 0 : i < 13 ? clut[1 + (D_80047DC0 + 16 - i) % 12] : clut[i];
        }
        d->cur = screen(d->ot, d->cur, hold ^ (was & hold), st, 0, 0);
        DrawSync(0);
        VSync(0);
        LoadImage(&area, (u_long *)turned);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        D_80047DC0++;
    }
    DrawSync(0);
    func_8001F378(db[0].pk);
    func_8001F378(db[1].pk);
    D_8004534C = buf;
}

/* The title picture and the name at its right; while the page slides the old name
   fades out */
static void *_records_title(u_long *ot, void *p, TexCell *title, S800896C0_F *font, char *now, char *old, s32 slide,
                            s32 x, s32 y) {
    u8 rgb[4];

    p = func_80012950(ot, p, x + 0x10, y + 0x10, title, 0x80);
    p = func_80012B6C(ot, p, title->tpage);
    rgb[3] = 0x20;
    if (slide > 0) {
        rgb[0] = rgb[1] = rgb[2] = slide * 128 / 30;
        p = func_80012C30(ot, p, font, 0x733E, x + 0x80, y + 0x18, old, rgb, 0x81);
        rgb[0] = rgb[1] = rgb[2] = 0x80 - slide * 128 / 30;
    } else {
        rgb[0] = rgb[1] = rgb[2] = 0x80;
    }
    return func_80012C30(ot, p, font, 0x733E, x + 0x80, y + 0x18, now, rgb, 0x81);
}

/* The arrows at the sides, where there is another page */
static void *_records_arrows(u_long *ot, void *p, ModeArrows *a, s32 left, s32 right, s32 x, s32 y) {
    if (left) {
        p = func_80012950(ot, p, x + 0xC, y + 0x28, &a->c[0], 0x80);
        p = func_80012B6C(ot, p, a->c[0].tpage);
    }
    if (right) {
        p = func_80012950(ot, p, x + 0x124, y + 0x28, &a->c[1], 0x80);
        p = func_80012B6C(ot, p, a->c[1].tpage);
    }
    return p;
}

/* Where the pages are while they slide (30 to 0): the new one, in *from the old one */
static s32 _slide(s32 slide, s32 now, s32 old, s32 *from) {
    s32 d = slide * slide * 0x140 / 900;

    if (old < now) {
        *from = d - 0x140;
        return d;
    }
    *from = 0x140 - d;
    return -d;
}

/* One of the three tables of a course */
static void *_table(s32 item, u_long *ot, void *p, s32 course, s32 x, s32 y, s32 open, s32 *news) {
    switch (item) {
    case 0: return s_comb_80089EB0(ot, p, course, x, y, open, news, 0);
    case 1: return s_comb_8008A50C(ot, p, course, x, y, open, news, 0);
    case 2: return s_comb_8008AB98(ot, p, course, x, y, open, news, 0);
    }
    return p;
}
#endif

#ifdef NON_MATCHING
/* The records of the courses: from course on, table item opened (closing = 1: just
   being closed). Returns the last state */
s32 func_80068B2C(s32 closing, s32 course, s32 item, s32 *news) {
    s32 st[7];

    st[2] = 0;
    st[4] = 0;
    if (closing == 1) {
        Sound_PlayEffect(4, 0x80);
        st[2] = 1;
        st[4] = 20;
    }
    st[0] = st[1] = course;
    st[3] = item;
    st[5] = 0;
    st[6] = (s32)news;
    _records(func_80068E34, st, &st[2]);
    return st[2];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068B2C);
#endif

#ifdef NON_MATCHING
/* A frame of it. st: 0 course, 1 the one before, 2 state (0 choose, 1 closing, 2
   opening, 3 a table is open, -1 end), 3 table, 4 frames to open or close, 5 frames
   the course still slides, 6 new records */
void *func_80068E34(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y) {
    TexCell title = D_8006FFF0;
    S800896C0_F font = sd_comb_80099A2C;
    ModeArrows arrows = D_80070008;
    s32 *news = (s32 *)st[6];
    s32 courses = g_Setup->unk34;
    s32 state = st[2];
    s32 course = -1, timer = -1, slide = -1;
    s32 turn = 0;
    s32 from, at, i;

    switch (state) {
    case 0:
        if (hit == -1 || st[5] >= 4) {
            break;
        }
        if (hit & 0x830) {
            state = -1;
        } else if (hit & 0x40) {
            Sound_PlayEffect(4, 0x80);
            state = 2;
            timer = 20;
        } else if ((hit & 0x1000) && st[3] > 0) {
            Sound_PlayEffect(1, 0x80);
            st[5] = 0;
            st[3]--;
        } else if ((hit & 0x4000) && st[3] < 2) {
            Sound_PlayEffect(1, 0x80);
            st[5] = 0;
            st[3]++;
        } else {
            turn = 1;
        }
        break;
    case 1:
        if (st[4] == 0) {
            state = 0;
        }
        break;
    case 2:
        if (st[4] == 0) {
            state = 3;
        }
        break;
    case 3:
        if (st[5] >= 4) {
            break;
        }
        if (hit & 0x70) {
            Sound_PlayEffect(4, 0x80);
            state = 1;
            timer = 20;
            slide = 0;
        } else {
            turn = 1;
        }
        break;
    }
    if (turn) {
        if ((hit & 0x8000) && st[0] > 0) {
            course = st[0] - 1;
        } else if ((hit & 0x2000) && st[0] < courses - 1) {
            course = st[0] + 1;
        }
        if (course >= 0) {
            Sound_PlayEffect(5, 0x80);
            slide = 30;
        }
    }

    p = _records_title(ot, p, &title, &font, D_80047DC4[st[0]], D_80047DC4[st[1]], st[5], x, y);
    at = st[5] > 0 ? _slide(st[5], st[0], st[1], &from) : 0;
    switch (st[2]) {
    case 0:
        if (st[5] > 0) {
            for (i = 0; i < 3; i++) {
                p = _table(i, ot, p, st[1], from + x, y + i * 0x30, 0, news);
            }
        }
        for (i = 0; i < 3; i++) {
            p = _table(i, ot, p, st[0], at + x, y + i * 0x30, 0, news);
        }
        if (hit != -1 && st[5] == 0) {
            p = s_comb_8008B9DC((u32 *)ot, p, x + 0x38, y + 0x3C + st[3] * 0x30, 0x64 - ((D_80047DC0 & 0xF) >> 1));
            p = _records_arrows(ot, p, &arrows, st[0] > 0, st[0] < courses - 1, x, y);
        }
        break;
    case 1:
        p = s_comb_80089C40(ot, p, st[3], st[0], st[4], st[6], x, y);
        break;
    case 2:
        p = s_comb_80089C40(ot, p, st[3], st[0], 20 - st[4], st[6], x, y);
        break;
    case 3:
        if (st[5] == 0) {
            p = _records_arrows(ot, p, &arrows, st[0] > 0, st[0] < courses - 1, x, y);
        }
        if (st[5] > 0) {
            p = _table(st[3], ot, p, st[1], from + x, y, 0x100, news);
        }
        p = _table(st[3], ot, p, st[0], at + x, y, 0x100, news);
        break;
    }

    if (course >= 0) {
        st[1] = st[0];
        st[0] = course;
    }
    if (timer >= 0) {
        st[4] = timer;
    }
    if (slide >= 0) {
        st[5] = slide;
    }
    if (st[4] > 0) {
        st[4]--;
    }
    if (st[5] > 0) {
        st[5]--;
    }
    st[2] = state;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068E34);
#endif

#include "ovl/shared/s_comb_80089C40.c"

#include "ovl/shared/s_comb_80089EB0.c"

#include "ovl/shared/s_comb_8008A50C.c"

#include "ovl/shared/s_comb_8008AB98.c"

#include "ovl/shared/s_comb_8008AFF8.c"

#include "ovl/shared/s_comb_8008B418.c"

#include "ovl/shared/s_comb_8008B604.c"

#include "ovl/shared/s_comb_8008B68C.c"

#include "ovl/shared/s_comb_8008B9DC.c"

#ifdef NON_MATCHING
/* The ranking of the big air courses (10 on); mark = the line to point out, -1 none */
void func_8006B7DC(s32 course, s32 mark) {
    s32 st[6];

    st[0] = st[1] = course - 10;
    st[2] = 1;
    st[3] = mark;
    st[4] = 0;
    st[5] = 0;
    _records(func_8006BAB4, st, &st[2]);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006B7DC);
#endif

#ifdef NON_MATCHING
/* A frame of it. st: 0 course, 1 the one before, 2 state (-1 end), 3 line, 5 frames
   the course still slides */
void *func_8006BAB4(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y) {
    TexCell title = D_80070140;
    S800896C0_F font = sd_omt_80093440;
    ModeArrows arrows = D_80070158;
    s32 state = st[2];
    s32 course = -1;
    s32 at = 0;
    s32 from;

    if (st[5] < 4 && hit != -1) {
        if (hit & 0x870) {
            state = -1;
        } else if ((hit & 0x8000) && st[0] > 0) {
            course = st[0] - 1;
        } else if ((hit & 0x2000) && st[0] < 2) {
            course = st[0] + 1;
        }
        if (course >= 0) {
            Sound_PlayEffect(5, 0x80);
        }
    }
    p = _records_title(ot, p, &title, &font, D_80047DEC[st[0]], D_80047DEC[st[1]], st[5], x, y);
    if (st[5] == 0 && hit != -1) {
        p = _records_arrows(ot, p, &arrows, st[0] > 0, st[0] < 2, x, y);
    }
    if (st[5] > 0) {
        at = _slide(st[5], st[0], st[1], &from);
        p = s_omt_800862C4(ot, p, st[1], from + x, y, st[3], 0);
    }
    p = s_omt_800862C4(ot, p, st[0], at + x, y, st[3], 0);
    if (course >= 0) {
        st[1] = st[0];
        st[0] = course;
        st[5] = 30;
    }
    if (st[4] > 0) {
        st[4]--;
    }
    if (st[5] > 0) {
        st[5]--;
    }
    st[2] = state;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006BAB4);
#endif

#include "ovl/shared/s_omt_800862C4.c"

#include "ovl/shared/s_main_sel_800783BC.c"

#include "ovl/shared/s_omt_80086C84.c"

#include "ovl/shared/s_main_sel_80078868.c"

#ifdef NON_MATCHING
/* The ranking of the half pipe; mark = the line to point out, -1 none */
void func_8006CD48(s32 mark) {
    s32 st[4];

    st[0] = 1;
    st[1] = mark;
    st[3] = 0;
    _records(func_8006D008, st, &st[0]);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006CD48);
#endif

#ifdef NON_MATCHING
/* A frame of it. st: 0 state (-1 end), 1 line */
void *func_8006D008(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y) {
    TexCell title = sd_main_sel_8007AB08;
    s32 state = st[0];

    if (hit != -1 && (hit & 0x870)) {
        state = -1;
    }
    p = func_80012950(ot, p, x + 0x10, y + 0x10, &title, 0x80);
    p = func_80012B6C(ot, p, title.tpage);
    p = s_hp_800885D8(ot, p, x, y, st[1], 0);
    st[0] = state;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006D008);
#endif

#include "ovl/shared/s_hp_800885D8.c"

#include "ovl/shared/s_main_sel_8007926C.c"

#include "ovl/shared/s_hp_80088E54.c"

#include "ovl/shared/s_hp_80088F20.c"

#include "ovl/shared/s_hp_8008836C.c"

#include "ovl/shared/s_hp_800884D0.c"

#include "ovl/shared/s_tm_800883D0.c"

#include "ovl/shared/s_tm_80088694.c"

#include "ovl/shared/s_tm_800888EC.c"

#include "ovl/shared/s_tm_80088A60.c"

#include "ovl/shared/s_tm_80088E38.c"

#include "ovl/shared/s_main_sel_80079B9C.c"

#include "ovl/shared/s_main_sel_80079CD4.c"

#include "ovl/shared/s_main_sel_80079E38.c"

#include "ovl/shared/s_mode_sel_8006EFA4.c"

#include "ovl/shared/s_mode_sel_8006EFDC.c"

#include "ovl/shared/s_mode_sel_8006F068.c"

#include "ovl/shared/s_mode_sel_8006F104.c"

#include "ovl/shared/s_mode_sel_8006F110.c"

#include "ovl/shared/s_mode_sel_8006F18C.c"

#include "ovl/shared/s_mode_sel_8006F1AC.c"

#include "ovl/shared/s_mode_sel_8006F1E8.c"

#include "ovl/shared/s_mode_sel_8006F224.c"

#include "ovl/shared/s_mode_sel_8006F248.c"

#include "ovl/shared/s_mode_sel_8006F26C.c"

#include "ovl/shared/s_mode_sel_8006F368.c"

#include "ovl/shared/s_mode_sel_8006F3FC.c"

#include "ovl/shared/s_mode_sel_8006F48C.c"

#include "ovl/shared/s_mode_sel_8006F524.c"

#include "ovl/shared/s_mode_sel_8006F5BC.c"

#include "ovl/shared/s_mode_sel_8006F5D4.c"

INCLUDE_ASM("asm/ovl/mode_sel/nonmatchings/mode_sel", s_mode_sel_8006F704);

INCLUDE_ASM("asm/ovl/mode_sel/nonmatchings/mode_sel", s_mode_sel_8006F738);

#include "ovl/shared/s_mode_sel_8006FA98.c"
