#define OVL_MAIN_SEL
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/main_sel/nonmatchings/main_sel"

extern u32 D_8007AE40[3];      /* DR_MODE before the semi-transparent parts */
extern u8 D_8007AE4C;          /* link cable: this side's state */
extern u8 D_8007AE50;          /* the other side's, 0xFF = it is gone */
extern s32 D_8005AB5C;         /* link state: 1 leads, 2 follows, -1 broken */
extern s16 D_8007AE3C;         /* who pressed the button: 0 pad 1, 1 pad 2 */
extern u32 *D_8007CDA0;        /* the ghost: first word 0 = there is none */
extern u32 *D_80058ACC;        /* next free primitive */
extern void Sound_PlayEffect();   /* sound: effect */
extern void Sound_PlayEffectOn();   /* sound */
extern void Sound_PlayPhraseOn();   /* sound: voice */
extern void Sound_PrepareLoad(void);
extern void Sound_StartLoad();
extern s16 Sound_IsLoading(void);
extern void Music_Stop();   /* music: stop */
extern void Music_Play();   /* music: play */
extern s32 func_8001C67C(GameState *state, s32 arg1); /* load the next part */
extern u8 func_8001BCB4(s32 timeout, u8 value);
s16 func_8005B6C8(s16 item, s16 *ask);
void s_main_sel_8005BA2C(ShGsOT *ot);
void func_8005BC48(ShGsOT *ot);
void *func_8005BF24(ShGsOT *ot, void *p, s16 state);
void *func_8005D33C(ShGsOT *ot, void *p, s16 n);
void s_main_sel_8005D7D0();
void func_8005E3AC(void);
void *func_8005E3F0(ShGsOT *ot, void *p, char *s, s32 x, s32 y, s16 colour, s16 font);
void func_8005FE6C(ShGsOT *ot, s16 player);
void func_8006040C(u32 *file);
void func_80064D54(ShGsOT *ot);
void func_80065BE8(u32 *file);
void func_8006A660(ShGsOT *ot, s16 player);
void func_8006AA78(u32 *file);
s16 func_80071110(ShGsOT *ot);
void func_80071A94(ShGsOT *ot);
void *s_comb_800896C0(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y);
void *s_omt_800860A0(u_long *ot, void *p, s32 keys, s32 *st, s32 x, s32 y);
void *s_hp_800884D0(u_long *ot, void *p, s32 keys, s32 *st, s32 x, s32 y);

#ifdef NON_MATCHING
static void _area(RECT *r, s32 x, s32 y, s32 w, s32 h) {
    r->x = x;
    r->y = y;
    r->w = w;
    r->h = h;
}
#endif

#ifdef NON_MATCHING
/* The menu before a race. state: unk4 ghost, unk8 and unkC[0] files, unkC[1] what
   to do with the ghost (2: forget it). Returns the next part of the game */
s16 ovl_main_sel_entry(GameState *state) {
    ShGsOT ot[2];
    u32 *boarders = (u32 *)state->unk8;
    u32 *courses = (u32 *)state->unkC[0];
    u32 *ghost = (u32 *)state->unk4;
    s16 keep = state->unkC[1];
    s16 ask = 0;   /* the question on the screen; 2: ending without a race */
    s32 item = 0, last = 0;
    s32 replay = 0;
    s32 signs = 0;
    void *saved = NULL;
    s32 mode, i, r;
    RECT area;
    void *p;
    u_long *org;
    s32 st[8];

    Sound_PrepareLoad();
    VSync(3);
    Sound_StartLoad(g_Setup->mode == 0 ? 4 : 2, 3, -1);
    while (Sound_IsLoading() != 0) {
    }
    Music_Play(3, 2);
    s_main_sel_8005BA2C(ot);
    func_8006040C(boarders);
    func_80065BE8(courses);
    func_8006AA78(courses);
    func_8005E3AC();
    SetDrawMode((DR_MODE *)D_8007AE40, 0, 0, GetTPage(0, 1, 0x140, 0xF0) & 0xFFFF, 0);
    D_8007AE3C = 0;
    g_Setup->unk16 = g_Setup->unk14;
    if (g_Setup->mode == 3) {
        g_Setup->sel[0].v[1] = 2;
        g_Setup->sel[1].v[1] = 2;
    }
    D_8007CDA0 = ghost;
    if (keep == 2) {
        keep = 0;
        *ghost = 0;
    }
    if (keep == 0 && g_Setup->mode == 0 && g_Setup->unk14 != 0) {
        _area(&area, 0, 0, 0x140, 0x100);
        saved = func_8001F1A0(0x50000);
        StoreImage(&area, saved);
        DrawSync(0);
    }
    if (g_Setup->mode == 0) { /* no boards with a sign in the competition */
        signs = g_Setup->unk3A;
        g_Setup->unk3A = 0;
    }
    mode = g_Setup->mode;
    if ((mode == 2 || mode == 5 || mode == 7 || mode == 8) && g_Setup->unk4A != -1) {
        /* the player's own board: the model's picture, his colours and picture */
        s_main_sel_8005D7D0(courses + courses[g_Setup->unk4A + 5]);
        _area(&area, 0x300, 0x1EA, 0x100, 1);
        LoadImage(&area, (u_long *)0x801F1E00);
        _area(&area, 0x340, 0x140, 0x40, 0x40);
        LoadImage(&area, (u_long *)0x801F2000);
    }
    D_8007AE4C = 5;
    D_8007AE50 = 5;
    if (mode == 4 && func_8001BCB4(-1, 5) != 5) {
        D_8007AE4C = 0xFF;
    }

    for (;;) {
        if (g_Setup->mode == 4 && ((D_8007AE50 & 0xF) >= 5 ? D_8007AE4C == 0xFF : 1)) {
            ask = 2;
            break;
        }
        if (ask != 0) {
            p = func_8005BF24(ot, D_80058ACC, 11);
            p = func_8005D33C(ot, p, ask);
        } else {
            p = func_8005BF24(ot, D_80058ACC, item);
        }
        D_80058ACC = (u32 *)p;
        func_8005BC48(ot);
        item = func_8005B6C8(item, &ask);
        if (last != (item & 0xF) && ask == 0) {
            Sound_PlayEffect(0, 0x7F, 0);
            last = item;
        }
        if (item & 0x4000) { /* back */
            if (ask != 0) {
                ask = 0;
            } else if ((g_Setup->mode != 0 || g_Setup->unk14 == 0) && g_Setup->mode != 4) {
                ask = 1;
            }
            item &= 0xF;
            continue;
        }
        if (item & 0x8000) {
            item &= 0xF;
            if (ask == 2) {
                break;
            }
            if (ask == 1) {
                ask = 0;
                continue;
            }
            if (item == 4) {
                Sound_PlayPhraseOn(0x20000, 2);
                break;
            }
            switch (item) {
            case 0:
                Sound_PlayEffect(4, 0x7F, 0);
                func_8005FE6C(ot, D_8007AE3C);
                break;
            case 1:
                if (D_8005AB5C == 2) {
                    Sound_PlayEffect(6, 0x7F, 0);
                } else {
                    Sound_PlayEffect(4, 0x7F, 0);
                    replay = func_80071110(ot);
                }
                break;
            case 2:
                if (D_8005AB5C == 2) {
                    Sound_PlayEffect(6, 0x7F, 0);
                } else {
                    Sound_PlayEffect(4, 0x7F, 0);
                    func_80064D54(ot);
                }
                break;
            case 3:
                if (g_Setup->sel[D_8007AE3C].v[0] >= 5) {
                    Sound_PlayEffect(6, 0x7F, 0);
                } else {
                    Sound_PlayEffect(4, 0x7F, 0);
                    func_8006A660(ot, D_8007AE3C);
                }
                break;
            case 5:
                mode = g_Setup->mode;
                Sound_PlayEffect(mode >= 2 && mode <= 4 ? 4 : 6, 0x7F, 0);
                func_80071A94(ot);
                break;
            }
        }
        if (replay != 0) {
            break;
        }
    }

    if (replay != 0) {
        DrawSync(0);
        Music_Stop();
        if (keep == 0 && g_Setup->mode == 0 && g_Setup->unk14 != 0) {
            func_8001F378(saved);
        }
        func_8001F378(boarders);
        func_8001F378(courses);
        g_Setup->mode = 2;
        func_8001C67C(state, 1);
        return 3;
    }

    if (D_8007AE4C != 0xFF) {
        D_8007AE4C = 6;
    }
    if (D_8005AB5C == 1) {
        D_8007AE4C |= (g_Setup->unk1E << 4) | (g_Setup->unk1C << 6);
    }
    for (i = 0;;) {
        D_80058ACC = (u32 *)func_8005BF24(ot, D_80058ACC, 11);
        func_8005BC48(ot);
        if (g_Setup->mode == 4) { /* until the other side is ready too */
            if (D_8007AE4C == 0xFF) {
                ask = 2;
                break;
            }
            if ((D_8007AE50 & 0xF) == 6) {
                break;
            }
        } else if (++i >= 16) {
            break;
        }
    }
    if (D_8005AB5C == 2) {
        g_Setup->unk1E = (D_8007AE50 >> 4) & 1;
        g_Setup->unk1C = D_8007AE50 >> 6;
    }
    mode = g_Setup->mode;
    if (ask == 0 && mode != 0 && mode != 8) { /* the records while loading */
        for (i = 0; i < 11; i++) {
            org = (u_long *)ot[GsGetActiveBuff()].org;
            p = func_8005E3F0(ot, D_80058ACC, "NOW LOADING...", 0xC0, 0x38, 1, 1);
            if (mode >= 2 && mode <= 4) {
                st[0] = st[1] = g_Setup->unk14;
                st[2] = st[3] = st[4] = st[5] = st[6] = 0;
                p = s_comb_800896C0(org, p, -1, st, -0xA0, -0x78);
            } else if (mode == 5) {
                st[0] = st[1] = g_Setup->unk14 - 10;
                st[2] = 1;
                st[3] = -1;
                st[4] = st[5] = 0;
                p = s_omt_800860A0(org, p, -1, st, -0xA0, -0x78);
            } else if (mode == 7) {
                st[0] = 1;
                st[1] = -1;
                st[2] = st[3] = 0;
                p = s_hp_800884D0(org, p, -1, st, -0xA0, -0x78);
            }
            D_80058ACC = (u32 *)p;
            func_8005BC48(ot);
        }
    }
    if (g_Setup->mode == 0) {
        s_main_sel_8005D7D0(courses + courses[12]);
        s_main_sel_8005D7D0(courses + courses[13]);
        DrawSync(0);
        g_Setup->unk3A = signs;
    }
    DrawSync(0);
    Music_Stop();
    if (keep == 0 && g_Setup->mode == 0 && g_Setup->unk14 != 0) {
        func_8001F378(saved);
    }
    func_8001F378(boarders);
    func_8001F378(courses);
    if (ask == 2) {
        func_8001C130(state, 1);
        return 3;
    }
    if (g_Setup->mode == 0) {
        Sound_PlayEffectOn(0xDC9, 0x800000, 8, 0xC0);
    }
    r = func_8001C67C(state, 0);
    return g_Setup->mode == 0 ? r : g_Setup->mode == 8 ? 3 : 6;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_main_sel_entry);
#endif

extern u16 sd_main_sel_8007CDA6, sd_main_sel_8007CDA8;   /* held, ports 1 and 2 */
extern u16 sd_main_sel_8007CDAE, sd_main_sel_8007CDB0;   /* new presses */
extern s16 D_8007AE3C;         /* who pressed the button: 0 pad 1, 1 pad 2 */
extern void Sound_PlayEffect();

#ifdef NON_MATCHING
/* The buttons of the menu before a race, two columns and three rows: 0 boarder,
   1 boarder of player 2, 2 course, 3 board, 4 start, 5 music. Returns the
   item, | 0x8000 chosen, | 0x4000 back; 0x8004 = start. *ask: 1 or 2 while the
   question "ok? yes / no" is on the screen */
s16 func_8005B6C8(s16 item, s16 *ask) {
    s32 two = 0;
    s32 press = sd_main_sel_8007CDAE;
    s32 held = sd_main_sel_8007CDA6;
    s32 i = item;

    if (g_Setup->mode == 3) {
        two = 1;
        press |= sd_main_sel_8007CDB0;
        held |= sd_main_sel_8007CDA8;
    }
    if (g_Setup->mode != 4 && *ask != 0) {
        if (press & 0x40) {
            Sound_PlayEffect(4, 0x7F, two);
            return i | 0x8000;
        }
        if (press & 0x30) {
            Sound_PlayEffect(5, 0x7F, two);
            return i | 0x4000;
        }
        if (press & 0x8000) {
            if (*ask == 1) {
                Sound_PlayEffect(0, 0x7F, two);
                *ask = 2;
            }
            return i;
        }
        if (press & 0x2000) {
            if (*ask == 2) {
                Sound_PlayEffect(0, 0x7F, two);
                *ask = 1;
            }
            return i;
        }
        return i & 0xF;
    }
    if (press & 0x30) {
        if (g_Setup->mode != 0) {
            Sound_PlayEffect(5, 0x7F, two);
        }
        return i | 0x4000;
    }
    if (press & 0x800) {
        return 0x8004;
    }
    if (held & 8) {
        return i;
    }
    if (press & 0x40) {
        if (two && (i == 0 || i == 3)) {
            Sound_PlayEffect(4, 0x7F, two);
            D_8007AE3C = sd_main_sel_8007CDAE & 0x40 ? 0 : 1;
        }
        return i | 0x8000;
    }
    /* player 2's boarder is only there with two players */
    two = g_Setup->mode >= 2 && g_Setup->mode <= 4;
    if (press & 0x1000) {
        i -= 2;
        if (i < 0) {
            i += 6;
        }
        if (i == 1 && !two) {
            i = 5;
        }
    } else if (press & 0x4000) {
        i += 2;
        if (i >= 6) {
            i -= 6;
        }
        if (i == 1 && !two) {
            i = 3;
        }
    } else if (press & 0xA000) { /* left, right: the other column */
        i ^= 1;
        if (i == 1 && !two) {
            i = 0;
        }
    }
    return i;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005B6C8);
#endif

#include "ovl/shared/s_main_sel_8005BA2C.c"

extern u32 D_8007AE40[3];      /* DR_MODE before the semi-transparent parts */
extern u8 D_8007AE4C;          /* link cable: this side's state */
extern u8 D_8007AE50;          /* the other side's, 0xFF = it is gone */
extern void func_8002F688();
extern void func_8002F750();
extern void func_8001BF08();
extern void FntFlush();
extern void GsSortClear();
extern void GsSwapDispBuff();
extern void GsClearOt();
extern s16 s_main_sel_80079CD4();
extern u8 s_main_sel_80079E38(void);
extern s32 D_8005AB5C;         /* link state: 1 leads, 2 follows, -1 broken */
void s_main_sel_8005BE14(void);

#ifdef NON_MATCHING
/* The end of a frame of the menus: read the pads, show the picture, start the
   next one; with the link cable also exchange the choices */
void func_8005BC48(ShGsOT *ot) {
    ShGsOT *o = &ot[GsGetActiveBuff()];
    s32 buf;

    addPrim(&o->org[14], D_8007AE40);
    s_main_sel_8005BE14();
    if (sd_main_sel_8007AE24 != 0) {
        FntFlush(-1);
    }
    DrawSync(0);
    VSync(sd_main_sel_8007CDA4);
    GsSwapDispBuff();
    GsSortClear(0, 0, 0, o);
    func_8002F688(o);
    buf = GsGetActiveBuff();
    GsClearOt(0, 0, &ot[buf]);
    func_8002F750(sd_main_sel_8007AE1C[buf]);
    if (g_Setup->mode == 4 && D_8007AE50 != 0xFF) {
        if (D_8005AB5C == -1) {
            D_8007AE4C = 0xFF;
            s_main_sel_80079CD4(0, g_Setup->sel[0].v, g_Setup->sel[1].v, 0xFF);
            func_8001BF08();
        } else {
            g_Setup->unk14 = s_main_sel_80079CD4(g_Setup->unk14, g_Setup->sel[0].v, g_Setup->sel[1].v, D_8007AE4C);
            D_8007AE50 = s_main_sel_80079E38();
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005BC48);
#endif

#include "ovl/shared/s_main_sel_8005BE14.c"

void *func_8005EB14(ShGsOT *ot, void *p, s16 on);
void *func_8005F890(ShGsOT *ot, void *p, s16 state);
void *func_80064B04(ShGsOT *ot, void *p, s16 state);
void *func_800698C8(ShGsOT *ot, void *p, s16 state);
void *func_800718B0(ShGsOT *ot, void *p, s16 state);

#ifdef NON_MATCHING
/* Draw the menu: state 0 to 5 the chosen item, 6 to 9 one part alone (the others
   get 11 = dark), 12 the background only */
void *func_8005BF24(ShGsOT *ot, void *p, s16 state) {
    s32 n = state & 0xF;
    s32 all = n <= 5 || n == 10 || n == 11 || n == 13;

    if (n == 12) {
        return func_8005EB14(ot, p, 0);
    }
    if (n >= 14) {
        return p;
    }
    p = func_8005EB14(ot, p, 1);
    p = func_800718B0(ot, p, all || n == 9 ? state : 11);
    p = func_8005F890(ot, p, all || n == 6 ? state : 11);
    p = func_80064B04(ot, p, all || n == 7 ? state : 11);
    return func_800698C8(ot, p, all || n == 8 ? state : 11);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005BF24);
#endif

extern POLY_FT4 *D_8007AE58;   /* the picture being made */
extern POLY_F4 *D_8007AE5C;

#ifdef NON_MATCHING
/* Start a picture: texture page (tx, ty), palette (cx, cy), brightness */
static POLY_FT4 *_menu_pic(POLY_FT4 **cur, void *p, s32 deep, s32 tx, s32 ty, s32 cx, s32 cy, s32 shade) {
    POLY_FT4 *q = p;

    *cur = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(deep, 0, tx, ty);
    q->clut = GetClut(cx, cy);
    q->r0 = q->g0 = q->b0 = shade;
    return q;
}

/* and put it into the list, at entry n (high = behind) */
static void *_menu_add(ShGsOT *ot, POLY_FT4 *q, s32 n) {
    addPrim(&ot[GsGetActiveBuff()].org[n], q);
    return q + 1;
}
#endif

#ifdef NON_MATCHING
/* A small symbol, 16 x 16: two of them */
void *func_8005C108(ShGsOT *ot, void *p, s32 x, s32 y, s16 first) {
    POLY_FT4 *q = _menu_pic(&D_8007AE58, p, 0, 0x240, 0x100, 0x3D0, 0x1C7, 0x7F);
    s32 v = first ? 0 : 0x10;

    MENU_PIC(q, 0xF0, v, 0xFF, v + 0xF, x - 0xA0, y - 0x78, x - 0x90, y - 0x68);
    return _menu_add(ot, q, 10);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C108);
#endif

extern s16 D_80079EC0[10];     /* heights of the gauge's parts */

#ifdef NON_MATCHING
/* A gauge: up to ten parts of 9 pixels, higher and higher, from the colour
   rgb[0..2] to rgb[4..6]. way 0: it grows to the left */
void *func_8005C36C(ShGsOT *ot, void *p, s32 x, s32 y, s16 value, s16 way, u8 *rgb) {
    POLY_F4 *q = p;
    u32 *entry = &ot[GsGetActiveBuff()].org[14];
    s32 dir = way ? 1 : -1;
    s32 dr = (rgb[4] - rgb[0]) / 10;
    s32 dg = (rgb[5] - rgb[1]) / 10;
    s32 db = (rgb[6] - rgb[2]) / 10;
    s32 n = value / 9;
    s32 i, w, x0;

    for (i = 0; i <= n; i++) {
        w = i < n ? 8 : value % 9;
        if (i == n && w == 0) {
            break;
        }
        D_8007AE5C = q;
        setlen(q, 5);
        setcode(q, 0x2A);
        q->r0 = rgb[0] + i * dr;
        q->g0 = rgb[1] + i * dg;
        q->b0 = rgb[2] + i * db;
        x0 = x - 0xA0 + i * dir * 9 - (way ? 0 : w);
        q->x0 = q->x2 = x0;
        q->x1 = q->x3 = x0 + w;
        q->y0 = q->y1 = y - (D_80079EC0[i] + 0x78);
        q->y2 = q->y3 = y - 0x78;
        addPrim(entry, q);
        q++;
    }
    return q;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C36C);
#endif

#ifdef NON_MATCHING
/* One of eight labels, 80 x 12 */
void *func_8005C8F0(ShGsOT *ot, void *p, s32 x, s32 y, s16 n) {
    static const u8 v[8] = {0, 0xC, 0x18, 0x24, 0x30, 0x3C, 0xE8, 0xF4};
    POLY_FT4 *q = _menu_pic(&D_8007AE58, p, 0, 0x240, 0x100, 0x3F0, 0x1C7, 0x7F);
    s32 u = n < 6 ? 0xA0 : 0x70;

    MENU_PIC(q, u, v[n], u + 0x4F, v[n] + 0xB, x - 0xA0, y - 0x78, x - 0x50, y - 0x6C);
    return _menu_add(ot, q, 13);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C8F0);
#endif

extern s16 D_8007AE54;         /* frames the sign has been in front */
extern s16 D_80079ED4[4];      /* how much larger it is then */

#ifdef NON_MATCHING
/* A sign of two pictures (n: 0 or 1), it grows while it is in front. state: 10
   bright, 11 dark */
void *func_8005CB70(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 n, s16 front) {
    POLY_FT4 *q;
    s32 shade = state == 10 ? 0x7F : state == 11 ? 0x32 : 0x4C;
    s32 d, u, v;

    if (front) {
        if (++D_8007AE54 >= 4) {
            D_8007AE54 = 3;
        }
    } else {
        D_8007AE54 = 0;
    }
    d = D_80079ED4[D_8007AE54];

    q = _menu_pic(&D_8007AE58, p, 0, 0x240, 0x100, 0x380, 0x1CF, shade);
    v = n ? 0xB0 : 0x80;
    MENU_PIC(q, 0xE0, v, 0xFF, v + 0x2F, x - (d + 0xA0), y - (d + 0x78), x + d - 0x80, y + d - 0x48);
    p = _menu_add(ot, q, front ? 2 : 0x1FFB);

    q = _menu_pic(&D_8007AE58, p, 0, 0x240, 0x100, 0x390, 0x1CF, shade);
    u = n ? 0xE0 : 0xD0;
    v = n ? 0xE0 : 0x48;
    y -= n ? 0 : 1;
    MENU_PIC(q, u, v, u + 0x1F, v + 0x1F, x - (d + 0xA0), y - (d + 0x70), x + d - 0x80, y + d - 0x50);
    return _menu_add(ot, q, front ? 1 : 0x1FFA);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CB70);
#endif

#ifdef NON_MATCHING
/* The question "ok?" with yes and no; the one that is not chosen (n: 1 or 2) is
   darker */
void *func_8005D33C(ShGsOT *ot, void *p, s16 n) {
    static const struct {
        s16 cx, u, v, w, h, x, y;
    } t[3] = {{0x3E0, 0xC8, 0xC0, 0x38, 0x40, -0x1C, -0x20},
              {0x3F0, 0x88, 0xD0, 0x20, 0x20, -0x20, 0},
              {0x3F0, 0xA8, 0xD0, 0x20, 0x20, 0, 0}};
    POLY_FT4 *q;
    s32 i;

    for (i = 0; i < 3; i++) {
        q = _menu_pic(&D_8007AE58, p, 0, 0x180, 0, t[i].cx, 0x1D0, i == n ? 0x4C : 0x7F);
        MENU_PIC(q, t[i].u, t[i].v, t[i].u + t[i].w - 1, t[i].v + t[i].h - 1, t[i].x, t[i].y, t[i].x + t[i].w,
                 t[i].y + t[i].h);
        p = _menu_add(ot, q, i != 0 ? 1 : 2);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D33C);
#endif

extern u32 D_8007AE60[];

#ifdef NON_MATCHING
/* Turn the colours of the palette of func_8005C108's symbols by one */
void func_8005D734(void) {
    RECT r;

    r.x = 0x3DC;
    r.y = 0x1C7;
    r.w = 1;
    r.h = 1;
    StoreImage(&r, (u_long *)D_8007AE60);
    r.x = 0x3D1;
    r.w = 0xB;
    MoveImage(&r, 0x3D2, 0x1C7);
    r.x = 0x3D1;
    r.w = 1;
    LoadImage(&r, (u_long *)D_8007AE60);
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D734);
#endif

#include "ovl/shared/s_main_sel_8005D7D0.c"

#include "ovl/shared/func_8005D8C4__main_sel.c"

/* Up to six words that fly through the picture: */
extern s16 D_8007AE9C[6];      /* place, */
extern s16 D_8007AEA8[6];
extern s16 D_8007AEB4[6];      /* step per frame to the middle of the screen, */
extern s16 D_8007AEC0[6];
extern s16 D_8007AECC[6];      /* size, */
extern s16 D_8007AED8[6];
extern s16 D_8007AEE4[6];      /* how much larger at each side, */
extern SVECTOR D_8007AEF0[6];  /* rotation; D_8007AE90: frame, 10 = none is on its way */
extern s16 D_8007AE90[];

#ifdef NON_MATCHING
/* Word n (its picture is q) flies from its box {x, y, w, h} to the middle of the
   screen and turns and grows, or comes back (back 1), in ten frames. Returns 1
   in the last one */
s16 func_8005D9B4(ShGsOT *ot, s16 *box, s16 back, s16 n, POLY_FT4 *q) {
    MATRIX m;
    SVECTOR in, out[4];
    s32 i, w, h, x, y, k, g;

    if (D_8007AE90[n] == 10) {
        D_8007AE90[n] = 0;
        D_8007AEF0[n].vx = 0;
        D_8007AEF0[n].vy = 0;
        D_8007AEF0[n].vz = 0;
        D_8007AECC[n] = box[2];
        D_8007AED8[n] = box[3];
        D_8007AE9C[n] = box[0] + 0xA0;
        D_8007AEA8[n] = box[1] + 0x78;
        D_8007AEB4[n] = (0xA0 - (D_8007AE9C[n] + D_8007AECC[n] / 2)) / 10;
        D_8007AEC0[n] = (0x78 - (D_8007AEA8[n] + D_8007AED8[n] / 2)) / 10;
        D_8007AEE4[n] = back ? 140 : 0;
    }
    if (back == 0) {
        D_8007AEF0[n].vz += 410;
        D_8007AEE4[n] += 14;
        k = D_8007AE90[n];
    } else {
        D_8007AEF0[n].vz -= 410;
        D_8007AEE4[n] -= 14;
        k = 10 - D_8007AE90[n];
    }
    RotMatrix(&D_8007AEF0[n], &m);
    w = D_8007AECC[n] / 2;
    h = D_8007AED8[n] / 2;
    g = D_8007AEE4[n];
    for (i = 0; i < 4; i++) {
        in.vx = i & 1 ? w + g : -w - g;
        in.vy = i & 2 ? h + g : -h - g;
        in.vz = 0;
        ApplyMatrixSV(&m, &in, &out[i]);
    }
    x = D_8007AE9C[n] - 0xA0 + w + k * D_8007AEB4[n];
    y = D_8007AEA8[n] - 0x78 + h + k * D_8007AEC0[n];
    q->r0 = q->g0 = q->b0 = 0x7F;
    q->x0 = out[0].vx + x;
    q->y0 = out[0].vy + y;
    q->x1 = out[1].vx + x;
    q->y1 = out[1].vy + y;
    q->x2 = out[2].vx + x;
    q->y2 = out[2].vy + y;
    q->x3 = out[3].vx + x;
    q->y3 = out[3].vy + y;
    addPrim(&ot[GsGetActiveBuff()].org[1], q);
    if (++D_8007AE90[n] != 10) {
        return 0;
    }
    if (back == 1 && n < 4) {
        Sound_PlayEffect(7, 0x7F, 0);
    }
    return 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D9B4);
#endif

extern s16 D_8007AE90[];

#ifdef NON_MATCHING
void func_8005E3AC(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        D_8007AE90[i] = 10;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E3AC);
#endif

extern POLY_FT4 *D_8007AF20;

#ifdef NON_MATCHING
/* Draw a text at (x, y). colour: 0 normal, 1 bright, 2 dark, 3 red, 4 green,
   5 blue, 6 yellow, 7 violet, 8 light blue; font: 0 to 2 */
void *func_8005E3F0(ShGsOT *ot, void *p, char *s, s32 x, s32 y, s16 colour, s16 font) {
    static const struct {
        s16 tx, ty, cx, cy, u, v, w, h;
    } t[3] = {{0x140, 0, 0x3E0, 0x1C7, 0x80, 0, 8, 12},
              {0x180, 0x100, 0x3A0, 0x1CF, 0x80, 0xB0, 8, 12},
              {0x140, 0, 0x310, 0x1D4, 0x60, 0x80, 8, 8}};
    static const u8 rgb[9][3] = {{0x4C, 0x4C, 0x4C}, {0x7F, 0x7F, 0x7F}, {0x32, 0x32, 0x32},
                                 {0xC0, 0x60, 0x60}, {0x60, 0xC0, 0x60}, {0x60, 0x60, 0xC0},
                                 {0xC0, 0xC0, 0x60}, {0xC0, 0x60, 0xC0}, {0x60, 0xC0, 0xC0}};
    s32 w = t[font].w, h = t[font].h;
    s32 len = strlen(s);
    s32 i, c, u, v, e;
    POLY_FT4 *q;

    e = font < 2 ? 1 : 0;
    for (i = 0; i < len; i++) {
        c = (u8)s[i] - ' ';
        if (c == 0) {
            continue;
        }
        q = _menu_pic(&D_8007AF20, p, 0, t[font].tx, t[font].ty, t[font].cx, t[font].cy, 0);
        u = c % 16 * w + t[font].u;
        v = c / 16 * h + t[font].v;
        MENU_PIC(q, u, v, u + w - e, v + h - e, x + i * w - 0xA0, y - 0x78, x + i * w + w - 0xA0, y + h - 0x78);
        if (colour >= 0 && colour < 9) {
            setRGB0(q, rgb[colour][0], rgb[colour][1], rgb[colour][2]);
        }
        p = _menu_add(ot, q, 5);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E3F0);
#endif

void *s_main_sel_8005EE0C(ShGsOT *ot, void *p, s16 on);
void *func_8005EB80(ShGsOT *ot, void *p, s16 on);
void *func_8005EFF8(ShGsOT *ot, void *p, s16 on);
void *func_8005F350(ShGsOT *ot, void *p, s16 on);

#ifdef NON_MATCHING
/* The background of the menus, darker when not on */
void *func_8005EB14(ShGsOT *ot, void *p, s16 on) {
    p = s_main_sel_8005EE0C(ot, p, on);
    p = func_8005EB80(ot, p, on);
    p = func_8005EFF8(ot, p, on);
    return func_8005F350(ot, p, on);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EB14);
#endif

extern POLY_FT4 *D_8007AF24;

#ifdef NON_MATCHING
/* The wall, 64 x 64 again and again */
void *func_8005EB80(ShGsOT *ot, void *p, s16 on) {
    POLY_FT4 *q;
    s32 i, k, x, y;

    for (i = 0; i < 5; i++) {
        for (k = 0; k < 4; k++) {
            q = _menu_pic(&D_8007AF24, p, 0, 0x1C0, 0x100, 0x320, 0x1C7, on ? 0x4C : 0x32);
            x = i * 64 - 0xA0;
            y = k * 64 - 0x78;
            MENU_PIC(q, 0xC0, 0xC0, 0xFF, 0xFF, x, y, x + 64, y + 64);
            p = _menu_add(ot, q, 0x1FFF);
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EB80);
#endif

#include "ovl/shared/s_main_sel_8005EE0C.c"

#ifdef NON_MATCHING
/* The street in front of it, in three parts */
void *func_8005EFF8(ShGsOT *ot, void *p, s16 on) {
    static const struct {
        s16 tx, ty, v, x, y, w, h;
    } t[3] = {{0x180, 0x100, 0, -0xA0, 0x18, 0x80, 0x60},
              {0x180, 0x100, 0x60, 0x20, 0x28, 0x80, 0x50},
              {0x140, 0, 0, -0x20, 0x38, 0x40, 0x40}};
    POLY_FT4 *q;
    s32 i;

    for (i = 0; i < 3; i++) {
        q = _menu_pic(&D_8007AF24, p, 1, t[i].tx, t[i].ty, 0x300, 0x1C1, on ? 0x4C : 0x32);
        MENU_PIC(q, 0, t[i].v, t[i].w, t[i].v + t[i].h, t[i].x, t[i].y, t[i].x + t[i].w, t[i].y + t[i].h);
        p = _menu_add(ot, q, 0x1FFD);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EFF8);
#endif

extern s16 D_8007AF28;

#ifdef NON_MATCHING
/* The fire in the barrel: six pictures of 64 x 16, two frames each */
void *func_8005F350(ShGsOT *ot, void *p, s16 on) {
    static const s16 x[6] = {-0x8C, -0x89, -0x8B, -0x8C, -0x8A, -0x8B};
    POLY_FT4 *q;
    s32 i, u, v;

    if (++D_8007AF28 >= 12) {
        D_8007AF28 = 0;
    }
    i = D_8007AF28 / 2;
    q = _menu_pic(&D_8007AF24, p, 0, 0x140, 0, 0x310 + i * 0x10, 0x1CF, on ? 0x4C : 0x32);
    u = i % 2 * 0x40;
    v = i / 2 * 0x10 + 0x40;
    MENU_PIC(q, u, v, u + 0x40, v + 0x10, x[i], 0x1A, x[i] + 0x40, 0x2A);
    return _menu_add(ot, q, 0x1FFA);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F350);
#endif

s16 func_80063AE8(s16 who, s16 way);
void *func_80062F94(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 who);
void *func_80063414(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 who);
void *func_80062748(ShGsOT *ot, void *p, s16 state);
void *func_8006299C(ShGsOT *ot, void *p, s32 x, s32 y, s16 state);

#ifdef NON_MATCHING
/* With L1 held, left and right change the boarder in the menu itself */
static void _quick_boarder(s16 player, s32 press) {
    s16 *who = &g_Setup->sel[player].v[0];

    if (press & 0x2000) {
        Sound_PlayEffect(3, 0x7F, 0);
        *who = func_80063AE8(*who, -1);
    } else if (press & 0x8000) {
        Sound_PlayEffect(3, 0x7F, 0);
        *who = func_80063AE8(*who, 1);
    }
}

/* Both players the same boarder in the same clothes */
static s32 _same_boarder(void) {
    s16 *a = g_Setup->sel[0].v, *b = g_Setup->sel[1].v;

    return a[0] == b[0] && a[2] == b[2] && a[3] == b[3];
}

static void _next_jacket(s16 *v) {
    if (++*v >= 3) {
        *v = 0;
    }
}
#endif

#ifdef NON_MATCHING
/* The boarder part of the menu. State: 0 chosen, | 0x3000 chosen but bright
   without a jump, 6 alone in front, 10 bright, 11 dark */
void *func_8005F890(ShGsOT *ot, void *p, s16 state) {
    Sel5 *sel = g_Setup->sel;
    s32 mode = g_Setup->mode;
    s32 word = state;
    s32 on;

    if (mode == 3) {
        if (((sd_main_sel_8007CDA6 | sd_main_sel_8007CDA8) & 8) && (state & 0xF) == 0) {
            _quick_boarder(0, sd_main_sel_8007CDAE);
            _quick_boarder(1, sd_main_sel_8007CDB0);
            if (sel[0].v[0] == sel[1].v[0] && sel[0].v[2] == sel[1].v[2] && sel[0].v[3] == sel[0].v[2]) {
                _next_jacket(&sel[1].v[2]);
            }
        }
    } else if ((mode != 0 || g_Setup->unk14 == 0) && (sd_main_sel_8007CDA6 & 8) && state == 0) {
        _quick_boarder(0, sd_main_sel_8007CDAE);
    }
    /* boarders 2 and 3 have only whole suits */
    if (g_Setup->unk22 != 0 && mode != 0) {
        if (sel[0].v[0] == 2 || sel[0].v[0] == 3) {
            sel[0].v[3] = sel[0].v[2];
        }
        if (sel[1].v[0] == 2 || sel[1].v[0] == 3) {
            sel[1].v[3] = sel[1].v[2];
        }
    }
    if (state & 0x3000) {
        if ((state & 0xF) == 0) {
            word = 10;
        }
    } else if (state == 6) {
        word = 10;
        state = 11;
    }
    p = func_8006299C(ot, p, 4, 0x10, word);
    if (mode == 3) {
        on = (state & 0xF) == 0;
        p = func_80063414(ot, p, 0x98, 0x10, on ? 10 : 11, sel[0].v[0]);
        p = func_80063414(ot, p, 0x98, 0x33, on ? 10 : 11, sel[1].v[0]);
        p = func_8005CB70(ot, p, 0x77, 7, on ? 10 : 11, 0, on);
        p = func_8005CB70(ot, p, 0x77, 0x2A, on ? 10 : 11, 1, on);
    } else {
        p = func_80062F94(ot, p, 0x7A, 0xC, state, sel[0].v[0]);
        p = func_80063414(ot, p, 0x40, 0x36, state, sel[0].v[0]);
    }
    p = func_80062748(ot, p, state & 0xF);
    /* link cable: the second console gives way */
    if (mode == 4 && _same_boarder() && D_8005AB5C == 2) {
        _next_jacket(&sel[0].v[2]);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F890);
#endif

extern POLY_FT4 *D_8007AF34;
extern s16 D_8007AF38[];       /* the boarder each player is choosing, */
extern s16 D_8007AF3C[2][2];   /* his jacket and trousers */
extern s16 D_8007AFD4[4];      /* box of a flying word */
extern s32 D_8007C028[];       /* the boarder's place */
extern s16 D_8007C038[];       /* and rotation */
s32 func_8005D8C4(void);
void func_80063D18(s16 *sel, s16 k);
void func_80063EA0(void);
void func_80064674(s16 who);
s16 func_80060C8C(ShGsOT *ot, s16 player);
s16 func_800615F8(ShGsOT *ot, s16 player);

#ifdef NON_MATCHING
static void _set_box(s16 *box, s32 x, s32 y, s32 w, s32 h) {
    box[0] = x;
    box[1] = y;
    box[2] = w;
    box[3] = h;
}

/* The picture of a word that flies (func_8005D9B4 places it), palette (0x300, cy).
   The packet pointer D_80058ACC goes on behind it */
static POLY_FT4 *_fly_title(POLY_FT4 **cur, void *p, s32 cy, s32 v0, s32 u1, s32 v1) {
    POLY_FT4 *q = _menu_pic(cur, p, 1, 0x1C0, 0x100, 0x300, cy, 0x7F);

    q->u0 = q->u2 = 0;
    q->u1 = q->u3 = u1;
    q->v0 = q->v1 = v0;
    q->v2 = q->v3 = v1;
    D_80058ACC = (u32 *)(q + 1);
    return q;
}

static POLY_FT4 *_boarder_word(void *p) {
    _set_box(D_8007AFD4, -0x9C, -0x68, 0x78, 0x20);
    return _fly_title(&D_8007AF34, p, 0x1C2, 0, 0x77, 0x1F);
}
#endif

#ifdef NON_MATCHING
/* The boarder window from the menu and back: choose the boarder (func_80060C8C),
   then, for the first four, the clothes (func_800615F8) */
void func_8005FE6C(ShGsOT *ot, s16 player) {
    s16 none[2];
    s32 i, k, r, state, end;
    s32 free = g_Setup->mode != 0 || g_Setup->unk14 == 0; /* not during a competition */
    POLY_FT4 *q;

    D_8007C028[0] = 0;
    D_8007C028[1] = -0x400;
    D_8007C028[2] = 0x2400;
    D_8007C038[0] = D_8007C038[1] = D_8007C038[2] = 0;
    for (k = 0; k < 2; k++) {
        D_8007AF38[k] = g_Setup->sel[k].v[0];
        D_8007AF3C[k][0] = g_Setup->sel[k].v[2];
        D_8007AF3C[k][1] = g_Setup->sel[k].v[3];
    }
    func_80063EA0();
    func_80064674(D_8007AF38[player]);
    none[0] = none[1] = 0;
    for (i = 0; i < 4; i++) {
        func_80063D18(none, i);
    }
    if (D_8007AF38[player] < 4) {
        func_80063D18(D_8007AF3C[player], D_8007AF38[player]);
    }
    do {
        q = _boarder_word(func_8005BF24(ot, D_80058ACC, 11));
        end = func_8005D9B4(ot, D_8007AFD4, 0, 0, q);
        func_8005BC48(ot);
    } while (!end);

    for (;;) {
        if (free) {
            r = func_80060C8C(ot, player);
            if (r == 0 || D_8007AF38[player] >= 4) {
                break;
            }
        }
        r = func_800615F8(ot, player);
        if (!free || r == 1) {
            break;
        }
        func_80063D18(D_8007AF3C[player], D_8007AF38[player]);
    }
    if (r != 0) {
        for (k = 0; k < 2; k++) {
            g_Setup->sel[k].v[0] = D_8007AF38[k];
            g_Setup->sel[k].v[2] = D_8007AF3C[k][0];
            g_Setup->sel[k].v[3] = D_8007AF3C[k][1];
        }
    }

    state = 11;
    for (end = 0;;) {
        q = _boarder_word(func_8005BF24(ot, D_80058ACC, state));
        if (!end) {
            end = func_8005D9B4(ot, D_8007AFD4, 1, 0, q);
        } else if (func_8005D8C4()) {
            func_8005BC48(ot);
            return;
        }
        func_8005BC48(ot);
        if (end) {
            state = 6;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FE6C);
#endif

/* A 3D object (GsCOORDINATE2, GsDOBJ2) */
typedef struct MsCoord {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct MsCoord *super;
    struct MsCoord *sub;
} MsCoord;
typedef struct {
    u32 attribute;
    MsCoord *coord2;
    void *tmd;
    s32 id;
} MsObj;

extern u32 *D_8007C0B0[4][3];  /* clothes of the first four boarders: jackets */
extern u32 *D_8007C0E0[4][3];  /* and trousers */
void s_main_sel_8005D7D0();

extern MsCoord D_8007AFDC;     /* the boarder: where he is */
extern s16 D_8007C040[7][2];   /* of each boarder two movements: length, */
extern s16 D_8007C05C[7][2];   /* first frame, */
extern u8 *D_8007C078[7][2];   /* data */
extern u8 *D_8007C110[7];      /* and his models */
extern s16 D_8007AF44[6];      /* the boarder window: the six labels, */
extern s16 D_8007AF50[7][6];   /* the gauges of the seven boarders, */
extern s16 D_8007AFA4[6][2];   /* where they are */
extern u8 D_8007AFBC[3][8];    /* and their colours */
extern void GsMapModelingData();
extern void GsInitCoordinate2();

#ifdef NON_MATCHING
/* Get everything for the boarder window. The file starts with a table of where
   things are: for each of the first four boarders three pairs of clothes, for
   all of them two movements and the models */
void func_8006040C(u32 *file) {
    static const s16 value[7][6] = {{6, 8, 4, 4, 6, 2},   {4, 4, 8, 1, 2, 10},   {4, 6, 4, 2, 6, 6},
                                    {5, 6, 2, 10, 10, 2}, {8, 8, 8, 7, 10, 8},   {8, 10, 2, 10, 10, 1},
                                    {4, 2, 10, 0, 10, 10}};
    static const s16 place[6][2] = {{20, 112}, {20, 158}, {20, 204}, {220, 112}, {220, 158}, {220, 204}};
    static const s16 label[6] = {3, 4, 5, 6, 7, 0};
    static const u8 colour[3][2][3] = {{{0x40, 0x7F, 0x7F}, {0, 0, 0x7F}},
                                       {{0x60, 0x7F, 0x60}, {0, 0x7F, 0}},
                                       {{0xC0, 0x40, 0x40}, {0x7F, 0, 0}}};
    u32 *t = file + 1;
    s32 i, k;

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++) {
            D_8007AFBC[i][k] = colour[i][0][k];
            D_8007AFBC[i][4 + k] = colour[i][1][k];
        }
    }
    for (i = 0; i < 6; i++) {
        for (k = 0; k < 7; k++) {
            D_8007AF50[k][i] = value[k][i];
        }
        D_8007AFA4[i][0] = place[i][0];
        D_8007AFA4[i][1] = place[i][1];
        D_8007AF44[i] = label[i];
    }
    for (i = 0; i < 7; i++) {
        if (i < 4) {
            for (k = 0; k < 3; k++) {
                D_8007C0B0[i][k] = file + *t++;
                D_8007C0E0[i][k] = file + *t++;
            }
        }
        for (k = 0; k < 2; k++) {
            D_8007C078[i][k] = (u8 *)(file + *t++);
            D_8007C040[i][k] = ((u32 *)D_8007C078[i][k])[1];
            D_8007C05C[i][k] = ((u32 *)D_8007C078[i][k])[3];
        }
        D_8007C110[i] = (u8 *)(file + *t++);
        GsMapModelingData(D_8007C110[i] + 4);
    }
    GsInitCoordinate2(0, &D_8007AFDC);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006040C);
#endif

extern u16 sd_main_sel_8007CDAA, sd_main_sel_8007CDAC; /* released, ports 1 and 2 */
void *func_80062250(ShGsOT *ot, void *p, s16 player, s16 *value, s16 title);
void *func_800624A8(ShGsOT *ot, void *p, s16 player, s16 title);
void func_80063F6C(ShGsOT *ot, s16 player);

#ifdef NON_MATCHING
/* The gauges grow to the boarder's values */
static void _grow_gauges(s16 player, s16 *value) {
    s32 i, max;

    for (i = 0; i < 6; i++) {
        max = D_8007AF50[D_8007AF38[player]][i] * 9;
        value[i] += 8;
        if (value[i] > max) {
            value[i] = max;
        }
    }
}

/* Player 2 has his own pad */
static void _use_pad(s16 player) {
    if (g_Setup->mode == 3 && player == 1) {
        sd_main_sel_8007CDAE = sd_main_sel_8007CDB0;
        sd_main_sel_8007CDA6 = sd_main_sel_8007CDA8;
        sd_main_sel_8007CDAA = sd_main_sel_8007CDAC;
    }
}

/* The window belongs to both players */
static void _use_both_pads(void) {
    if (g_Setup->mode == 3) {
        sd_main_sel_8007CDAE |= sd_main_sel_8007CDB0;
        sd_main_sel_8007CDA6 |= sd_main_sel_8007CDA8;
        sd_main_sel_8007CDAA |= sd_main_sel_8007CDAC;
    }
}
#endif

#ifdef NON_MATCHING
/* Choose the boarder: left and right push him out of the picture and the next one
   in. Returns 1 chosen, 0 back */
s16 func_80060C8C(ShGsOT *ot, s16 player) {
    static const s16 speed[10] = {768, 1024, 1024, 1280, 1280, 1024, 768, 512, 256, 256};
    s16 value[6];
    s32 free = g_Setup->mode != 0 || g_Setup->unk14 == 0;
    s32 i, end, chosen;
    s32 way = 0, step = 0;
    void *p;
    POLY_FT4 *q;

    for (i = 0; i < 6; i++) {
        value[i] = 0;
    }
    for (end = 0;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        q = _boarder_word(func_80062250(ot, p, player, value, end));
        if (!end) {
            end = func_8005D9B4(ot, D_8007AFD4, 1, 0, q);
        } else if (func_8005D8C4()) {
            func_8005BC48(ot);
            break;
        }
        func_8005BC48(ot);
        D_8007C038[1] += 0x40;
        _grow_gauges(player, value);
    }

    for (;;) {
        func_8005D734();
        p = func_8005BF24(ot, D_80058ACC, 12);
        p = func_80062250(ot, p, player, value, 1);
        if (g_Setup->mode == 3) {
            p = func_8005CB70(ot, p, 0x10, 0x20, 10, player, 1);
        }
        if (way == 0 && free) {
            p = func_8005C108(ot, p, 0xC8, 0x68, 1);
            p = func_8005C108(ot, p, 0x68, 0x68, 0);
        }
        D_80058ACC = (u32 *)p;
        func_8005BC48(ot);
        D_8007C038[1] += 0x40;
        _grow_gauges(player, value);
        if (way != 0) {
            D_8007C028[0] += way * speed[step++];
            if (step == 4) {
                D_8007C028[0] = way < 0 ? 0x1000 : -0x1000;
                D_8007AF38[player] = func_80063AE8(D_8007AF38[player], way);
                func_80064674(D_8007AF38[player]);
                for (i = 0; i < 6; i++) {
                    value[i] = 0;
                }
            }
            if (step == 10) {
                way = 0;
                step = 0;
            }
            continue;
        }
        _use_pad(player);
        if (sd_main_sel_8007CDAE & 0x40) {
            Sound_PlayEffect(4, 0x7F, 0);
            chosen = 1;
            break;
        }
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F, 0);
            chosen = 0;
            break;
        }
        if (free) {
            if (sd_main_sel_8007CDAE & 0x8000) {
                Sound_PlayEffect(3, 0x7F, 0);
                way = 1;
            } else if (sd_main_sel_8007CDAE & 0x2000) {
                Sound_PlayEffect(3, 0x7F, 0);
                way = -1;
            }
        }
    }

    if (chosen && D_8007AF38[player] >= 4) {
        func_80063F6C(ot, player);
    }
    for (;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        q = _boarder_word(func_80062250(ot, p, player, value, 0));
        end = func_8005D9B4(ot, D_8007AFD4, 0, 0, q);
        func_8005BC48(ot);
        if (end) {
            return chosen;
        }
        if (D_8007AF38[player] < 4) {
            D_8007C038[1] += 0x40;
        }
        _grow_gauges(player, value);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060C8C);
#endif

void *func_8006375C(ShGsOT *ot, void *p, s16 second);

#ifdef NON_MATCHING
/* The second word of the title (the clothes), flying as word 4 */
static void *_clothes_word(ShGsOT *ot, void *p, s16 back) {
    POLY_FT4 *q = _menu_pic(&D_8007AF34, p, 0, 0x240, 0x100, 0x3F0, 0x1CF, 0x7F);

    q->u0 = q->u2 = 0x50;
    q->u1 = q->u3 = 0xA0;
    q->v0 = q->v1 = 0x18;
    q->v2 = q->v3 = 0x30;
    _set_box(D_8007AFD4, -0x50, -0x60, 0x78, 0x20);
    func_8005D9B4(ot, D_8007AFD4, back, 4, q);
    return q + 1;
}
#endif

#ifdef NON_MATCHING
/* Choose jacket (row 0) and trousers (row 1) of the boarder. Returns 1 chosen,
   0 back */
s16 func_800615F8(ShGsOT *ot, s16 player) {
    s32 who = D_8007AF38[player];
    s16 *wear = D_8007AF3C[player];
    Sel5 *sel = &g_Setup->sel[player];
    s32 suit = g_Setup->unk22 != 0 && g_Setup->mode != 0 && (who == 2 || who == 3);
    s32 row = 0;
    s32 end, chosen, way, y;
    s16 *w;
    void *p;

    if (who != sel->v[0]) {
        wear[0] = 0;
        wear[1] = 0;
    }
    for (end = 0;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        p = func_800624A8(ot, p, player, end);
        D_80058ACC = (u32 *)p;
        if (!end) {
            p = _boarder_word(_clothes_word(ot, p, 1));
            end = func_8005D9B4(ot, D_8007AFD4, 1, 0, p);
        } else if (func_8005D8C4()) {
            func_8005BC48(ot);
            break;
        }
        func_8005BC48(ot);
        D_8007C038[1] += 0x40;
    }

    for (;;) {
        func_8005D734();
        p = func_8005BF24(ot, D_80058ACC, 12);
        p = func_800624A8(ot, p, player, 1);
        if (!suit) {
            p = func_8006375C(ot, p, row);
        }
        if (g_Setup->mode == 3) {
            p = func_8005CB70(ot, p, 0x10, 0x20, 10, player, 1);
        }
        y = suit ? 0x68 : row == 0 ? 0x58 : 0x88;
        p = func_8005C108(ot, p, 0xC8, y, 1);
        p = func_8005C108(ot, p, 0x68, y, 0);
        D_80058ACC = (u32 *)p;
        func_8005BC48(ot);
        D_8007C038[1] += 0x40;
        _use_pad(player);
        if (sd_main_sel_8007CDAE & 0x40) {
            if (g_Setup->mode == 3 && D_8007AF3C[0][0] == D_8007AF3C[1][0] && D_8007AF3C[0][1] == D_8007AF3C[1][1] &&
                D_8007AF38[0] == D_8007AF38[1]) {
                Sound_PlayEffect(6, 0x7F, 0); /* not the same for both */
            } else {
                Sound_PlayEffect(4, 0x7F, 0);
                chosen = 1;
                break;
            }
        }
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F, 0);
            chosen = 0;
            break;
        }
        way = sd_main_sel_8007CDAE & 0x8000 ? 1 : sd_main_sel_8007CDAE & 0x2000 ? -1 : 0;
        if (way != 0) {
            Sound_PlayEffect(3, 0x7F, 0);
            w = &wear[suit ? 0 : row];
            *w += way;
            if (*w >= 3) {
                *w = 0;
            } else if (*w < 0) {
                *w = 2;
            }
            if (suit) {
                wear[1] = wear[0];
            }
            func_80063D18(wear, who);
        } else if (!suit) {
            if (sd_main_sel_8007CDAE & 0x1000) {
                if (row != 0) {
                    Sound_PlayEffect(3, 0x7F, 0);
                    row = 0;
                }
            } else if ((sd_main_sel_8007CDAE & 0x4000) && row == 0) {
                Sound_PlayEffect(3, 0x7F, 0);
                row = 1;
            }
        }
    }

    if (!chosen) {
        wear[0] = who != sel->v[0] ? 0 : sel->v[2];
        wear[1] = who != sel->v[0] ? 0 : sel->v[3];
    } else if (who < 4) {
        func_80063F6C(ot, player);
    }
    do {
        p = func_8005BF24(ot, D_80058ACC, 12);
        p = func_800624A8(ot, p, player, 0);
        p = _boarder_word(_clothes_word(ot, p, 0));
        end = func_8005D9B4(ot, D_8007AFD4, 0, 0, p);
        func_8005BC48(ot);
    } while (!end);
    return chosen;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800615F8);
#endif

extern POLY_FT4 *D_8007AF34;
extern s16 D_8007AF38[];       /* the boarder each player has chosen */
extern s16 D_8007AF44[6];      /* the boarder window: the six labels, */
extern s16 D_8007AF50[7][6];   /* the gauges of the seven boarders, */
extern s16 D_8007AFA4[6][2];   /* where they are */
extern u8 D_8007AFBC[3][8];    /* and their colours */
extern s32 D_8007C028[];
extern s16 D_8007C038[];
void *func_8006299C(ShGsOT *ot, void *p, s32 x, s32 y, s16 state);
void *func_80062DD0(ShGsOT *ot, void *p);
void *func_80062F94(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 who);
void *func_80063414(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 who);
s16 func_80064830(ShGsOT *ot, s16 who, s16 k, s16 still, s32 *pos, s16 *rot);

#ifdef NON_MATCHING
/* The boarder window: portrait, name and six gauges (values in pixels) */
static void *_boarder_parts(ShGsOT *ot, void *p, s32 who, s16 *value, s32 unit) {
    s32 i, right;

    p = func_80062F94(ot, p, 0xDC, 0x10, 10, who);
    p = func_80063414(ot, p, 0x101, 0x3A, 10, who);
    for (i = 0; i < 6; i++) {
        p = func_8005C8F0(ot, p, D_8007AFA4[i][0], D_8007AFA4[i][1], D_8007AF44[i]);
        /* the first three gauges start behind their label and grow to the left */
        right = i >= 3;
        p = func_8005C36C(ot, p, D_8007AFA4[i][0] + (right ? 0 : 0x50), D_8007AFA4[i][1], value[i] * unit, right,
                          D_8007AFBC[i % 3]);
    }
    return p;
}

/* and the boarder himself in 3D */
static void *_boarder_window(ShGsOT *ot, void *p, s32 who, s16 *value, s32 unit) {
    p = _boarder_parts(ot, p, who, value, unit);
    D_80058ACC = (u32 *)p;
    func_80064830(ot, who, 0, 1, D_8007C028, D_8007C038);
    return D_80058ACC;
}
#endif

#ifdef NON_MATCHING
/* The boarder window while the gauges move: value[] has their lengths */
void *func_80062250(ShGsOT *ot, void *p, s16 player, s16 *value, s16 title) {
    if (title) {
        p = func_8006299C(ot, p, 4, 0x10, 10);
    }
    return _boarder_window(ot, p, D_8007AF38[player], value, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80062250);
#endif

#ifdef NON_MATCHING
/* The same with the boarder's own values */
void *func_800624A8(ShGsOT *ot, void *p, s16 player, s16 title) {
    if (title) {
        p = func_8006299C(ot, p, 4, 0x10, 10);
        p = func_80062DD0(ot, p);
    }
    return _boarder_window(ot, p, D_8007AF38[player], D_8007AF50[D_8007AF38[player]], 9);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800624A8);
#endif

#ifdef NON_MATCHING
/* The blue spot behind the boarder: bright when chosen, else half transparent */
void *func_80062748(ShGsOT *ot, void *p, s16 state) {
    s32 on = state == 0 || state == 10;
    POLY_FT4 *q = _menu_pic(&D_8007AF34, p, 0, 0x200, 0x100, 0x330, 0x1C7, on ? 0x7F : state == 11 ? 0x32 : 0x4C);

    MENU_PIC(q, 0, 0x40, 0xD0, 0xA0, -0x9C, -0x76, 0x34, -0x16);
    if (!on) {
        setSemiTrans(q, 1);
    }
    return _menu_add(ot, q, 0x1FFE);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80062748);
#endif

extern s16 D_8007AF2C;         /* the word BOARDER: step of the jump, */
extern s16 D_8007AF30;         /* frames since the last one */

#ifdef NON_MATCHING
/* The word BOARDER. While chosen (state 0) it jumps forward every 31 frames */
void *func_8006299C(ShGsOT *ot, void *p, s32 x, s32 y, s16 state) {
    static const s16 grow[7] = {0, 0x14, 0x28, 0x14, 0x10, 0xC, 8};
    POLY_FT4 *q;
    s32 on = state == 0 || state == 10;
    s32 d;

    if (state == 0) {
        if (++D_8007AF2C >= 7) {
            D_8007AF2C = 6;
        }
        if (++D_8007AF30 >= 31) {
            D_8007AF30 = 0;
            D_8007AF2C = 0;
        }
    } else {
        D_8007AF2C = 0;
        D_8007AF30 = 0;
    }
    d = grow[D_8007AF2C];
    q = _menu_pic(&D_8007AF34, p, 1, 0x1C0, 0x100, 0x300, 0x1C2, on ? 0x7F : state == 11 ? 0x32 : 0x4C);
    MENU_PIC(q, 0, 0, 0x77, 0x1F, x - (d + 0xA0), y - (d + 0x78), x + d - 0x28, y + d - 0x58);
    return _menu_add(ot, q, on ? 0x1FF9 : 0x1FFB);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006299C);
#endif

#ifdef NON_MATCHING
/* The second word of the boarder window's title */
void *func_80062DD0(ShGsOT *ot, void *p) {
    POLY_FT4 *q = _menu_pic(&D_8007AF34, p, 0, 0x240, 0x100, 0x3F0, 0x1CF, 0x7F);

    MENU_PIC(q, 0x50, 0x18, 0xA0, 0x30, -0x50, -0x60, 0, -0x48);
    return _menu_add(ot, q, 0x1FF8);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80062DD0);
#endif

#ifdef NON_MATCHING
/* The portrait of a boarder (0 to 6), 64 x 80 */
void *func_80062F94(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 who) {
    static const struct {
        s16 tx, u, v, cy;
    } t[7] = {{0x140, 0, 0x50, 0x1C8},    {0x140, 0x40, 0x50, 0x1C9}, {0x140, 0x40, 0xA0, 0x1CB},
              {0x140, 0, 0xA0, 0x1CA},    {0x140, 0x40, 0, 0x1CD},    {0x140, 0, 0, 0x1CC},
              {0x180, 0, 0xB0, 0x1CE}};
    s32 on = state == 0 || state == 10;
    s32 e = who == 6 ? 1 : 0;
    s32 u = t[who].u, v = t[who].v;
    POLY_FT4 *q = _menu_pic(&D_8007AF34, p, 1, t[who].tx, 0x100, 0x300, t[who].cy,
                            on ? 0x7F : state == 11 ? 0x32 : 0x4C);

    MENU_PIC(q, u, v, u + 0x40 - e, v + 0x50 - e, x - 0xA0, y - 0x78, x - 0x60, y - 0x28);
    return _menu_add(ot, q, on ? 0x1FF8 : 0x1FFC);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80062F94);
#endif

#ifdef NON_MATCHING
/* The name of a boarder, 48 x 32 */
void *func_80063414(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 who) {
    static const u8 uv[7][2] = {{0x50, 0xA0}, {0xB0, 0xA0}, {0x80, 0xA0}, {0x50, 0xC0},
                                {0x80, 0xC0}, {0xB0, 0xC0}, {0x80, 0xE0}};
    s32 e = who == 6 ? 1 : 0;
    s32 u = uv[who][0], v = uv[who][1];
    POLY_FT4 *q = _menu_pic(&D_8007AF34, p, 0, 0x140, 0, 0x300, 0x1D0, state == 0 || state == 10 ? 0x7F : 0x4C);

    MENU_PIC(q, u, v, u + 0x30 - e, v + 0x20 - e, x - 0xA0, y - 0x78, x - 0x70, y - 0x58);
    return _menu_add(ot, q, 0x1FF7);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80063414);
#endif

#ifdef NON_MATCHING
/* Two labels and their symbol; the other way round in the second case */
void *func_8006375C(ShGsOT *ot, void *p, s16 second) {
    static const struct {
        s16 cx, cy, u, v, w, x, y;
    } t[2][3] = {{{0x3B0, 0x1CF, 0, 0x90, 0x30, -0x18, 0x10},
                  {0x3B0, 0x1CF, 0x30, 0x90, 0x30, 0, -0x60},
                  {0x310, 0x1D0, 0x40, 0xD0, 0x10, 0x30, -0x60}},
                 {{0x3B0, 0x1CF, 0, 0x90, 0x30, 0, -0x60},
                  {0x3B0, 0x1CF, 0x30, 0x90, 0x30, -0x18, -0x20},
                  {0x310, 0x1D0, 0x40, 0xE0, 0x10, 0x30, -0x60}}};
    POLY_FT4 *q;
    s32 i, k = second ? 1 : 0;

    for (i = 0; i < 3; i++) {
        q = _menu_pic(&D_8007AF34, p, 0, 0x140, 0, t[k][i].cx, t[k][i].cy, 0x7F);
        MENU_PIC(q, t[k][i].u, t[k][i].v, t[k][i].u + t[k][i].w, t[k][i].v + 0x10, t[k][i].x, t[k][i].y,
                 t[k][i].x + t[k][i].w, t[k][i].y + 0x10);
        p = _menu_add(ot, q, 1);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006375C);
#endif

#ifdef NON_MATCHING
/* The boarder after (way < 0) or before who. Modes 2 to 5
   and 8 have everybody who is free (g_Setup->unk38), mode 7 all but the last,
   the others only the first four */
s16 func_80063AE8(s16 who, s16 way) {
    s16 list[8];
    s32 mode = g_Setup->mode;
    s32 all = (mode >= 2 && mode <= 5) || mode == 8;
    s32 n = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        list[i] = -1;
    }
    for (i = 0; i < 7; i++) {
        if ((g_Setup->unk38 >> i) & 1) {
            list[n++] = i;
        }
    }
    for (i = 0; i < 7 && list[i] != who; i++) {
    }
    if (way < 0) {
        i++;
        if (all || mode == 7) {
            if (i >= 7 || list[i] < 0 || (mode == 7 && list[i] == 6)) {
                i = 0;
            }
        } else if (i >= 4) {
            i = 0;
        }
    } else if (--i < 0) {
        if (all || mode == 7) {
            i = n > 1 ? n - 1 : 0;
            if (mode == 7 && list[i] == 6) {
                i--;
            }
        } else {
            i = 3;
        }
    }
    return list[i];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80063AE8);
#endif

#ifdef NON_MATCHING
/* Dress boarder k: jacket sel[0], trousers sel[1]; the three small pictures of the
   jackets turn until the one worn is on top */
void func_80063D18(s16 *sel, s16 k) {
    u32 strip[0x600];
    RECT area;
    s32 i, x;

    s_main_sel_8005D7D0(D_8007C0B0[k][sel[0]]);
    s_main_sel_8005D7D0(D_8007C0E0[k][sel[1]]);
    if (g_Setup->unk22 != 0 && g_Setup->mode != 0 && (k == 2 || k == 3)) {
        return;
    }
    x = k * 64 + 0x200;
    area.x = x;
    area.w = 0x30;
    area.h = 0x20;
    for (i = 0; i < sel[0]; i++) {
        area.y = 0xA0;
        StoreImage(&area, (u_long *)strip);
        area.y = 0xC0;
        MoveImage(&area, x, 0xA0);
        area.y = 0xE0;
        MoveImage(&area, x, 0xC0);
        LoadImage(&area, (u_long *)strip);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80063D18);
#endif

#ifdef NON_MATCHING
/* The light of the boarder window: three grey lights */
void func_80063EA0(void) {
    struct {
        s32 vx, vy, vz;
        u8 r, g, b, pad;
    } light[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        light[i].vx = 0;
        light[i].vy = 1 - i;
        light[i].vz = 1;
        light[i].r = light[i].g = light[i].b = 0x60 - i * 0x20;
        GsSetFlatLight(i, &light[i]);
    }
    GsSetAmbient(0x800, 0x800, 0x800);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80063EA0);
#endif

extern s16 g_PhraseVolume;         /* volume of the music */
extern void Sound_SetVolumes();   /* sound: volume */
extern void Sound_PlayPhraseOn();   /* sound: voice */
void func_800647CC(s16 who, s16 k);

#ifdef NON_MATCHING
static void _chosen_frame(ShGsOT *ot, s16 player) {
    s32 who = D_8007AF38[player];
    void *p = func_8005BF24(ot, D_80058ACC, 12);

    p = func_8006299C(ot, p, 4, 0x10, 10);
    if (who < 4) {
        p = func_80062DD0(ot, p);
    }
    p = _boarder_parts(ot, p, who, D_8007AF50[who], 9);
    if (g_Setup->mode == 3) {
        p = func_8005CB70(ot, p, 0x10, 0x20, 10, player, 1);
    }
    D_80058ACC = (u32 *)p;
}
#endif

#ifdef NON_MATCHING
/* The boarder has been chosen: he turns to the front, says his word and moves */
void func_80063F6C(ShGsOT *ot, s16 player) {
    s32 who = D_8007AF38[player];
    s32 volume, n;

    for (;;) {
        _chosen_frame(ot, player);
        func_80064830(ot, who, 0, 1, D_8007C028, D_8007C038);
        func_8005BC48(ot);
        if ((D_8007C038[1] & 0xFFF) == 0) {
            break;
        }
        D_8007C038[1] += D_8007C038[1] & 0x7F ? 0x40 : 0x80;
    }
    func_800647CC(who, 1);
    volume = g_PhraseVolume;
    if (volume != 0) {
        Sound_SetVolumes(-1, volume + 50 >= 0x100 ? 0xFF : volume + 50, -1);
    }
    Sound_PlayPhraseOn(0x10000, who + 8);
    /* until the movement is over and ten frames more */
    for (n = 0; n != 10;) {
        _chosen_frame(ot, player);
        if (func_80064830(ot, who, 1, n, D_8007C028, D_8007C038) == 0) {
            n++;
        }
        func_8005BC48(ot);
    }
    Sound_SetVolumes(-1, volume, -1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80063F6C);
#endif

extern MsCoord D_8007AFDC;     /* the boarder: where he is, */
extern s32 D_8007B02C[3];      /* list of his parts, */
extern MsObj D_8007B038[30];   /* the parts */
extern MsCoord D_8007B218[30];
extern s32 D_8007BB78[];
extern s16 D_8007C040[7][2];   /* of each boarder two movements: length, */
extern s16 D_8007C05C[7][2];   /* first frame, */
extern u8 *D_8007C078[7][2];   /* data */
extern u8 *D_8007C110[7];      /* and his models */
extern void *D_8007C164;       /* the movement under way */
extern s16 D_8007C168;         /* and its frame */
extern s32 D_8007AC1C[];
void s_main_sel_80074D10();
void *s_comb_8009711C();

#ifdef NON_MATCHING
/* Make the boarder who ready and start his first movement */
void func_80064674(s16 who) {
    s32 i, first = 0;

    s_main_sel_80074D10(D_8007B02C, D_8007B038, D_8007B218, D_8007BB78, 30);
    s_comb_8009711C(0, D_8007C078[who][0] + 8, D_8007B02C, D_8007AC1C, D_8007C110[who] + 4, 0);
    /* the part that hangs on no other one */
    for (i = 0; i < 30; i++) {
        if (D_8007B038[i].id != -1 && D_8007B038[i].coord2->super == 0) {
            first = i;
            break;
        }
    }
    D_8007B038[first].coord2->super = &D_8007AFDC;
    func_800647CC(who, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064674);
#endif

#ifdef NON_MATCHING
/* Start movement k (0 waiting, 1 chosen) of the boarder who */
void func_800647CC(s16 who, s16 k) {
    D_8007C164 = D_8007C078[who][k] + 8;
    D_8007C168 = D_8007C05C[who][k];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800647CC);
#endif

extern MATRIX D_80058E20;      /* no rotation */
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void GsSetLightMatrix();
extern void func_80032908();

#ifdef NON_MATCHING
/* Draw the boarder who at pos, turned by rot, and go on in movement k unless
   still. Returns 0 when it is over */
s16 func_80064830(ShGsOT *ot, s16 who, s16 k, s16 still, s32 *pos, s16 *rot) {
    MsObj *part;
    MATRIX m;
    s32 i;

    if (!still) {
        D_8007C164 = s_comb_8009711C(D_8007C168, D_8007C164, D_8007B02C, D_8007AC1C, D_8007C110[who] + 4, 2);
    }
    m = D_80058E20;
    RotMatrix((SVECTOR *)rot, &m);
    D_8007AFDC.coord = m;
    D_8007AFDC.coord.t[0] = pos[0];
    D_8007AFDC.coord.t[1] = pos[1];
    D_8007AFDC.coord.t[2] = pos[2];
    D_8007AFDC.flg = 0;
    for (i = 0, part = D_8007B038; i < 30; i++, part++) {
        part->coord2->flg = 0;
        if (part->id != -1 && part->tmd != 0) {
            GsGetLs(part->coord2, &m);
            GsSetLsMatrix(&m);
            GsSetLightMatrix(&m);
            func_80032908(part, &ot[GsGetActiveBuff()], 1, 0x1F800000);
        }
    }
    if (still) {
        return 0;
    }
    if (++D_8007C168 == D_8007C05C[who][k] + D_8007C040[who][k]) {
        D_8007C168--;
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064830);
#endif

#include "ovl/shared/func_80064B04__main_sel.c"

extern POLY_FT4 *sd_main_sel_8007C184;
extern u32 *D_8007C188[10];        /* the courses' pictures (TIM) */
extern s16 D_8007C1B0;             /* the course shown, */
extern s16 D_8007C1B8;             /* how many can be chosen */
extern s16 D_8007C1BC;             /* and the first of them */
extern s32 D_8007C3A8[];           /* the model's place */
extern s16 D_8007C3B8[];           /* and rotation */
extern u16 D_80047DC0;             /* random numbers: counts while the player waits */
void *func_80066468(ShGsOT *ot, void *p, s16 y, s16 mode, s16 title);
s16 func_80069534(s16 way);
void *s_comb_800896C0(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y);
void *s_omt_800860A0(u_long *ot, void *p, s32 keys, s32 *st, s32 x, s32 y);
void *s_hp_800884D0(u_long *ot, void *p, s32 keys, s32 *st, s32 x, s32 y);

#ifdef NON_MATCHING
static POLY_FT4 *_course_word(void *p) {
    return _fly_title(&sd_main_sel_8007C184, p, 0x1C4, 0xC0, 0x5F, 0xFF);
}

static void _course_picture(s32 course) {
    s_main_sel_8005D7D0(D_8007C188[course - D_8007C1BC]);
}
#endif

#ifdef NON_MATCHING
/* The course window from the menu and back. Left and right: the next course; down:
   the window moves up (scroll) and the records come in from below */
void func_80064D54(ShGsOT *ot) {
    static const s16 speed[8] = {128, 256, 484, 788, 788, 484, 256, 128};
    s32 mode = g_Setup->mode;
    s16 box[4];
    s32 race[8], air[6], pipe[4]; /* states of the three kinds of records */
    s32 way = 0, step = 0;        /* to another course */
    s32 scroll = 0, y = 0;
    s32 fade = 0;
    s32 end, chosen, state, keys;
    void *p;
    POLY_FT4 *q;
    u_long *org;

    D_8007C3B8[0] = 0x180;
    D_8007C3B8[1] = 0;
    D_8007C3B8[2] = 0;
    D_8007C3A8[0] = -0x100;
    D_8007C3A8[1] = 0x100;
    D_8007C3A8[2] = 0x640;
    race[2] = 1;
    air[2] = 1;
    pipe[0] = 1;
    D_8007C1B0 = g_Setup->unk14;
    _set_box(box, -0x94, -0x26, 0x60, 0x40);
    do {
        q = _course_word(func_8005BF24(ot, D_80058ACC, 11));
        end = func_8005D9B4(ot, box, 0, 1, q);
        func_8005BC48(ot);
    } while (!end);
    _set_box(box, -0x98, -0x68, 0x60, 0x40);
    for (end = 0;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        q = _course_word(func_80066468(ot, p, 0, mode, end));
        if (!end) {
            end = func_8005D9B4(ot, box, 1, 1, q);
        } else if (func_8005D8C4()) {
            func_8005BC48(ot);
            break;
        }
        func_8005BC48(ot);
        D_8007C3B8[1] -= 0x10;
    }

    for (;;) {
        _use_both_pads();
        func_8005D734();
        p = func_8005BF24(ot, D_80058ACC, 12);
        if (way == 0 && scroll == 0 && y != -0xF0) {
            if (D_8007C1B0 != D_8007C1BC) {
                p = func_8005C108(ot, p, 0x18, 0x88, 0);
            }
            if (D_8007C1B0 != D_8007C1BC + D_8007C1B8 - 1) {
                p = func_8005C108(ot, p, 0xAC, 0x88, 1);
            }
        }
        if (y != -0xF0) {
            p = func_80066468(ot, p, y, mode, 1);
        }
        if (y != 0) {
            org = (u_long *)ot[GsGetActiveBuff()].org;
            keys = sd_main_sel_8007CDA4 != 0 ? -1 : sd_main_sel_8007CDAE;
            if (mode >= 2 && mode <= 4) {
                p = s_comb_800896C0(org, p, keys, race, -0xA0, y + 0x78);
            } else if (mode == 5) {
                p = s_omt_800860A0(org, p, keys, air, -0xA0, y + 0x78);
            } else if (mode == 7) {
                p = s_hp_800884D0(org, p, keys, pipe, -0xA0, y + 0x78);
            }
        }
        D_80058ACC = (u32 *)p;
        func_8005BC48(ot);
        _use_both_pads();
        D_8007C3B8[1] -= 0x10;
        if (fade != 0) {
            fade = func_80069534(fade);
        }
        if (way != 0) {
            D_8007C3A8[0] += way * speed[step++];
            if (step == 4) {
                if (way > 0) {
                    D_8007C3A8[0] = -0x778;
                    D_8007C1B0--;
                } else {
                    D_8007C3A8[0] = 0x578;
                    D_8007C1B0++;
                }
                _course_picture(D_8007C1B0);
                fade = func_80069534(1);
            } else if (step == 8) {
                step = 0;
                way = 0;
            }
            continue;
        }
        if (scroll < 0) {
            y -= 20;
            D_8007C3A8[1] -= 100;
            if (y == -0xF0) {
                sd_main_sel_8007CDA4 = 0;
                scroll = 0;
            }
            continue;
        }
        if (scroll > 0) {
            y += 20;
            D_8007C3A8[1] += 100;
            if (y == 0) {
                scroll = 0;
            }
            continue;
        }
        D_80047DC0++;
        if (y == -0xF0) { /* the records are there */
            if ((race[2] == 0 && (sd_main_sel_8007CDAE & 0x830)) || air[2] == -1 || pipe[0] == -1) {
                Sound_PlayEffect(5, 0x7F, 0);
                sd_main_sel_8007CDA4 = 2;
                scroll = 1;
            }
            continue;
        }
        if (sd_main_sel_8007CDAE & 0x40) {
            Sound_PlayEffect(4, 0x7F, 0);
            chosen = 1;
            break;
        }
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F, 0);
            chosen = 0;
            break;
        }
        if (sd_main_sel_8007CDAE & 0x8000) {
            if (D_8007C1B0 != D_8007C1BC) {
                Sound_PlayEffect(3, 0x7F, 0);
                way = 1;
                fade = func_80069534(2);
            }
        } else if (sd_main_sel_8007CDAE & 0x2000) {
            if (D_8007C1B0 != D_8007C1BC + D_8007C1B8 - 1) {
                Sound_PlayEffect(3, 0x7F, 0);
                way = -1;
                fade = func_80069534(2);
            }
        } else if ((sd_main_sel_8007CDAE & 0x4000) && g_Setup->unk26 == 0 && mode != 0 && mode != 8) {
            scroll = -1;
            Sound_PlayEffect(0, 0x7F, 0);
            if (mode >= 2 && mode <= 4) {
                race[0] = race[1] = D_8007C1B0;
                race[2] = race[3] = race[4] = race[5] = race[6] = 0;
            } else if (mode == 5) {
                air[0] = air[1] = D_8007C1B0 - 10;
                air[2] = 1;
                air[4] = air[5] = 0;
            } else if (mode == 7) {
                pipe[0] = 1;
                pipe[1] = -1;
                pipe[2] = pipe[3] = 0;
            }
        }
    }

    for (;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        q = _course_word(func_80066468(ot, p, y, mode, 0));
        if (func_8005D9B4(ot, box, 0, 1, q)) {
            break;
        }
        func_8005BC48(ot);
        D_8007C3B8[1] -= 0x10;
    }
    if (mode != 0 && chosen) {
        g_Setup->unk14 = D_8007C1B0;
        if (mode >= 2 && mode <= 4) {
            g_Setup->unk16 = D_8007C1B0; /* its music */
        }
    } else {
        _course_picture(g_Setup->unk14);
    }

    state = 11;
    _set_box(box, -0x94, -0x26, 0x60, 0x40);
    for (end = 0;;) {
        q = _course_word(func_8005BF24(ot, D_80058ACC, state));
        if (!end) {
            end = func_8005D9B4(ot, box, 1, 1, q);
        } else if (func_8005D8C4()) {
            func_8005BC48(ot);
            return;
        }
        func_8005BC48(ot);
        if (end) {
            state = 7;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064D54);
#endif

/* GsF_LIGHT */
typedef struct {
    s32 vx, vy, vz;
    u8 r, g, b, pad;
} MsLight;

extern u32 *D_8007C188[10];        /* the courses' pictures (TIM) */
extern s16 D_8007C1B0;             /* the course shown, */
extern s16 D_8007C1B4;             /* the one the numbers were reset for, */
extern s16 D_8007C1B8;             /* how many can be chosen */
extern s16 D_8007C1BC;             /* and the first of them */
extern MsObj *D_8007C1C0;
extern MsCoord *D_8007C1C4;
extern MsLight D_8007C1C8[10][3];
void s_main_sel_8005D7D0();
extern void *func_8001F1A0();
extern void GsMapModelingData();
extern void GsInitCoordinate2();
extern void GsLinkObject4();

#ifdef NON_MATCHING
/* Get the courses of this mode out of the file: from word 8 on, for each course
   where its model and where its picture is */
void func_80065BE8(u32 *file) {
    static const u8 light[16][3] = {{0x60, 0x60, 0x60}, {0x70, 0x60, 0x60}, {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60},
                                    {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60}, {0x40, 0x40, 0x50}, {0x60, 0x60, 0x60},
                                    {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60},
                                    {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60}, {0x60, 0x60, 0x60}};
    u32 *model[10];
    const u8 *c;
    s32 n = 0;      /* courses in the file */
    s32 i, k;

    switch (g_Setup->mode) {
    case 0: /* competition: the race and the big air of this round */
        D_8007C1BC = g_Setup->unk14;
        D_8007C1B8 = n = 2;
        break;
    case 2:
    case 3:
    case 4:
        n = 10;
        D_8007C1B8 = g_Setup->unk26 ? g_Setup->unk36 : g_Setup->unk34;
        D_8007C1BC = 0;
        break;
    case 5: /* big air */
        D_8007C1B8 = n = 3;
        D_8007C1BC = 10;
        break;
    case 7: /* half-pipe */
        D_8007C1B8 = n = 1;
        D_8007C1BC = 14;
        break;
    case 8: /* board park */
        D_8007C1B8 = n = 1;
        D_8007C1BC = 15;
        break;
    }
    for (i = 0; i < 10; i++) {
        model[i] = file + file[8 + (i < n ? i : 0) * 2];
        if (i < n) {
            D_8007C188[i] = file + file[9 + i * 2];
        }
    }
    s_main_sel_8005D7D0(D_8007C188[g_Setup->unk14 - D_8007C1BC]);
    D_8007C1C0 = func_8001F1A0(D_8007C1B8 * sizeof(MsObj));
    D_8007C1C4 = func_8001F1A0(D_8007C1B8 * sizeof(MsCoord));
    for (i = 0; i < D_8007C1B8; i++) {
        c = light[g_Setup->mode == 0 && i == 1 ? 10 : D_8007C1BC + i];
        for (k = 0; k < 3; k++) {
            MsLight *l = &D_8007C1C8[i][k];

            l->vx = 0;
            l->vy = 0;
            l->vz = 1;
            l->r = c[0];
            l->g = c[1];
            l->b = c[2];
        }
        GsMapModelingData(model[i] + 1);
        GsInitCoordinate2(0, &D_8007C1C4[i]);
        GsLinkObject4(model[i] + 3, &D_8007C1C0[i], 0);
        D_8007C1C0[i].coord2 = &D_8007C1C4[i];
        D_8007C1C0[i].attribute = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80065BE8);
#endif

extern char *D_8007AC50[];         /* names of the courses */
extern s16 D_8007AC90[];           /* the big air of each round of the competition */
extern s32 D_8007C3A8[];           /* the model's place */
extern s16 D_8007C3B8[];           /* and rotation */
void *func_80066B00(ShGsOT *ot, void *p, s32 x, s32 y, s16 sel);
void *func_8006688C(ShGsOT *ot, void *p, s32 x, s32 y, s16 sel);
void *func_80066F44(ShGsOT *ot, void *p, s32 x, s32 y, s16 sel);
void *func_80067168(ShGsOT *ot, void *p, s32 y);
void *func_8006733C(ShGsOT *ot, void *p, s32 y);
void *func_80067B8C(ShGsOT *ot, void *p, s32 y);
void *func_80067EF8(ShGsOT *ot, void *p, s32 y);
void *func_800682DC(ShGsOT *ot, void *p, s32 y);
void *func_80068618(ShGsOT *ot, void *p, s32 y);
void *func_80068A4C(ShGsOT *ot, void *p, s32 y);
void *func_80068D80(ShGsOT *ot, void *p, s32 y);
void *func_80068FB0(ShGsOT *ot, void *p, s32 y);
void func_80069350(ShGsOT *ot, s32 *pos, s16 *rot);

#ifdef NON_MATCHING
/* The course window at height y: name, figures and records, and the model */
void *func_80066468(ShGsOT *ot, void *p, s16 y, s16 mode, s16 title) {
    if (title) {
        p = func_80066B00(ot, p, 8, y + 0x10, 10);
    }
    p = func_8006688C(ot, p, 3, y + 0xF, 10);
    p = func_80066F44(ot, p, 0x53, y + 0x17, 10);
    if (mode == 0 && D_8007C1B0 != D_8007C1BC) { /* the big air of the competition */
        p = func_8005E3F0(ot, p, D_8007AC50[D_8007AC90[D_8007C1BC]], 0x10, y + 0x50, 1, 1);
        p = func_80067EF8(ot, p, y);
        p = func_800682DC(ot, p, y);
    } else if (mode == 0 || (mode >= 2 && mode <= 5) || mode == 7 || mode == 8) {
        p = func_8005E3F0(ot, p, D_8007AC50[D_8007C1B0], 0x10, y + 0x50, 1, 1);
        switch (mode) {
        case 5:
            p = func_80067EF8(ot, p, y);
            p = func_800682DC(ot, p, y);
            p = func_80067168(ot, p, y);
            break;
        case 7:
            p = func_80068618(ot, p, y);
            p = func_80068A4C(ot, p, y);
            p = func_80067168(ot, p, y);
            break;
        case 8:
            p = func_80068D80(ot, p, y);
            p = func_80068FB0(ot, p, y);
            break;
        default:
            p = func_8006733C(ot, p, y);
            p = func_80067B8C(ot, p, y);
            if (mode != 0 && g_Setup->unk26 == 0) {
                p = func_80067168(ot, p, y);
            }
            break;
        }
    }
    D_80058ACC = (u32 *)p;
    func_80069350(ot, D_8007C3A8, D_8007C3B8);
    return D_80058ACC;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80066468);
#endif

#include "ovl/shared/func_8006688C.c"

#include "ovl/shared/func_80066B00.c"

#include "ovl/shared/func_80066F44.c"

#ifdef NON_MATCHING
/* Pictures of one texture page, all of them y lower */
typedef struct {
    s16 cx, cy, u, v, w, h, x, y;
} MsPic;

static void *_info_pics(ShGsOT *ot, void *p, s32 y, const MsPic *t, s32 n) {
    POLY_FT4 *q;

    for (; n > 0; n--, t++) {
        q = _menu_pic(&sd_main_sel_8007C184, p, 0, 0x180, 0, t->cx, t->cy, 0x7F);
        MENU_PIC(q, t->u, t->v, t->u + t->w, t->v + t->h, t->x, y + t->y, t->x + t->w, y + t->y + t->h);
        p = _menu_add(ot, q, 0x1FFC);
    }
    return p;
}

/* A number on its way up: n, but not over max */
static s32 _up_to(u32 n, s32 max) {
    return (u32)max < n ? max : (s32)n;
}

/* and one step further */
static void _count_on(u32 *n) {
    *n += 0x100;
    if (*n > 360000) {
        *n = 360000;
    }
}

/* A text of the list on the right */
static void *_info_text(ShGsOT *ot, void *p, char *s, s32 x, s32 y) {
    return func_8005E3F0(ot, p, s, x, (s16)y, 1, 1);
}

static void *_info_int(ShGsOT *ot, void *p, char *format, s32 v, s32 x, s32 y) {
    char s[16];

    sprintf(s, format, (s16)v);
    return _info_text(ot, p, s, x, y);
}

/* v in tenths */
static void *_info_tenths(ShGsOT *ot, void *p, s32 v, s32 x, s32 y) {
    char s[16];

    v = (s16)v;
    sprintf(s, "%2d.%1d", v / 10, v % 10);
    return _info_text(ot, p, s, x, y);
}

/* v in 1/1000 seconds */
static void *_info_time(ShGsOT *ot, void *p, u32 v, s32 x, s32 y) {
    char s[16];

    sprintf(s, "%1d'%02d'%03d", (s16)(v / 60000), (s16)(v / 1000 % 60), (s16)(v % 1000));
    return _info_text(ot, p, s, x, y);
}
#endif

#ifdef NON_MATCHING
/* The word RANK below the figures */
void *func_80067168(ShGsOT *ot, void *p, s32 y) {
    static const MsPic t[1] = {{0x360, 0x1D2, 0xD0, 0x64, 0x28, 0x10, 0x5A, 0x58}};

    return _info_pics(ot, p, y, t, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80067168);
#endif

extern u32 D_8007C174;             /* the figures count up: races, */
extern u32 D_8007C178;             /* big air, */
extern u32 D_8007C17C;             /* half-pipe, */
extern u32 D_8007C180;             /* board park */
void *s_main_sel_8006917C(ShGsOT *ot, void *p, s32 y);

#ifdef NON_MATCHING
/* The figures of a race course: length, largest and average slope, the
   records for time, tricks and total (marked when they are the player's) and the
   official time */
void *func_8006733C(ShGsOT *ot, void *p, s32 y) {
    static const s16 length[10] = {8869, 9863, 10400, 9233, 5580, 12833, 12246, 9833, 8880, 4316};
    static const s16 max_slope[10] = {284, 322, 496, 340, 349, 413, 498, 347, 627, 585};
    static const s16 slope[10] = {168, 231, 294, 235, 226, 308, 401, 296, 462, 302};
    static const s16 target[10][3] = {{1, 55, 0}, {2, 0, 0},  {1, 53, 0}, {2, 14, 0}, {1, 11, 0},
                                      {2, 30, 0}, {2, 8, 0}, {1, 55, 0}, {2, 6, 0},  {1, 5, 0}};
    s32 k = D_8007C1B0;
    CourseRecords *rec = &g_Setup->course[k];
    u32 n;

    if (D_8007C1B4 != k) {
        D_8007C174 = 0;
        D_8007C1B4 = k;
    }
    n = D_8007C174;
    p = _info_int(ot, p, "%5d", _up_to(n * 3, length[k]), 0x100, y + 0x17);
    p = _info_tenths(ot, p, _up_to(n >> 3, max_slope[k]), 0x108, y + 0x2B);
    p = _info_tenths(ot, p, _up_to(n / 9, slope[k]), 0x108, y + 0x3F);
    p = _info_time(ot, p, _up_to(n * 70, rec->table[0][0].value), 0xF5, y + 0x6F);
    if (((u16)g_Setup->unk40 >> k) & 1) {
        p = s_main_sel_8006917C(ot, p, (s16)(y + 0x6F));
    }
    p = _info_int(ot, p, "%5d", _up_to(n * 2, (s16)rec->table[1][0].value), 0xFB, y + 0x80);
    if (((u16)g_Setup->unk42 >> k) & 1) {
        p = s_main_sel_8006917C(ot, p, (s16)(y + 0x80));
    }
    p = _info_int(ot, p, "%5d", _up_to(n * 2, (s16)rec->table[2][0].value), 0xFB, y + 0x92);
    if (((u16)g_Setup->unk44 >> k) & 1) {
        p = s_main_sel_8006917C(ot, p, (s16)(y + 0x92));
    }
    n = _up_to(n * 70, target[k][0] * 60000 + target[k][1] * 1000 + target[k][2]);
    p = _info_time(ot, p, n, 0xE3, y + 0xB8);
    _count_on(&D_8007C174);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006733C);
#endif

#ifdef NON_MATCHING
/* The labels of these figures */
void *func_80067B8C(ShGsOT *ot, void *p, s32 y) {
    static const MsPic t[3] = {{0x300, 0x1D4, 0, 0, 0x68, 0x46, 0x30, -0x68},
                               {0x320, 0x1D4, 0, 0x46, 0x68, 0x50, 0x30, -0x22},
                               {0x330, 0x1D4, 0, 0x96, 0x68, 0x22, 0x30, 0x2E}};

    return _info_pics(ot, p, y, t, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80067B8C);
#endif

#ifdef NON_MATCHING
/* The figures of a big air: length, largest slope, no average, and the record */
void *func_80067EF8(ShGsOT *ot, void *p, s32 y) {
    static const s16 length[3] = {333, 666, 500};
    static const s16 max_slope[3] = {200, 370, 480};
    s32 k = g_Setup->mode == 0 ? D_8007AC90[D_8007C1BC] - 10 : D_8007C1B0 - D_8007C1BC;
    u32 n;

    if (D_8007C1B4 != D_8007C1B0) {
        D_8007C178 = 0;
        D_8007C1B4 = D_8007C1B0;
    }
    n = D_8007C178;
    p = _info_int(ot, p, "%5d", _up_to(n >> 3, length[k]), 0x100, y + 0x17);
    p = _info_tenths(ot, p, _up_to(n / 12, max_slope[k]), 0x108, y + 0x2B);
    p = _info_text(ot, p, "____", 0x108, y + 0x3F);
    p = _info_int(ot, p, "%5d", _up_to(n / 6, g_Setup->event[k].best[0].value), 0xF8, y + 0x65);
    _count_on(&D_8007C178);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80067EF8);
#endif

#ifdef NON_MATCHING
/* The labels of these */
void *func_800682DC(ShGsOT *ot, void *p, s32 y) {
    static const MsPic t[2] = {{0x300, 0x1D4, 0, 0, 0x68, 0x46, 0x30, -0x68},
                               {0x340, 0x1D0, 0x68, 0x96, 0x68, 0x22, 0x30, -0x22}};

    return _info_pics(ot, p, y, t, 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800682DC);
#endif

#ifdef NON_MATCHING
/* The figures of the half-pipe and its record */
void *func_80068618(ShGsOT *ot, void *p, s32 y) {
    u32 n = D_8007C17C;

    p = _info_int(ot, p, "%3d", _up_to(n / 10, 800), 0x10A, y + 0x1A);
    p = _info_int(ot, p, "%2d", _up_to(n / 120, 20), 0x112, y + 0x32);
    p = _info_int(ot, p, "%2d", _up_to(n / 33, 83), 0x112, y + 0x4A);
    p = _info_int(ot, p, "%2d", _up_to(n / 120, 20), 0x115, y + 0x62);
    p = _info_int(ot, p, "%2d", _up_to(n / 100, 26), 0x112, y + 0x7C);
    p = _info_int(ot, p, "0.%1d", _up_to(n / 350, 7), 0xF6, y + 0x93);
    p = _info_int(ot, p, "%2d", _up_to(n / 36, 85), 0x120, y + 0x93);
    p = _info_tenths(ot, p, _up_to(n / 6, g_Setup->best[0].value), 0xF8, y + 0xB5);
    _count_on(&D_8007C17C);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068618);
#endif

#ifdef NON_MATCHING
/* The labels of these */
void *func_80068A4C(ShGsOT *ot, void *p, s32 y) {
    static const MsPic t[2] = {{0x330, 0x1D0, 0x68, 0, 0x68, 0x96, 0x30, -0x68},
                               {0x340, 0x1D0, 0x68, 0x96, 0x68, 0x22, 0x30, 0x2E}};

    return _info_pics(ot, p, y, t, 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068A4C);
#endif

#ifdef NON_MATCHING
/* The figures of the board park */
void *func_80068D80(ShGsOT *ot, void *p, s32 y) {
    u32 n = D_8007C180;

    p = _info_int(ot, p, "%4d", _up_to(n * 3, 7833), 0x108, y + 0x17);
    p = _info_tenths(ot, p, _up_to(n >> 3, 360), 0x108, y + 0x2B);
    p = _info_tenths(ot, p, _up_to(n / 9, 124), 0x108, y + 0x3F);
    _count_on(&D_8007C180);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068D80);
#endif

#ifdef NON_MATCHING
/* The labels of these */
void *func_80068FB0(ShGsOT *ot, void *p, s32 y) {
    static const MsPic t[1] = {{0x300, 0x1D4, 0, 0, 0x68, 0x46, 0x30, -0x68}};

    return _info_pics(ot, p, y, t, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068FB0);
#endif

#include "ovl/shared/s_main_sel_8006917C.c"

extern MATRIX *TransMatrix();
struct S80069814;
void s_main_sel_80069814(struct S80069814 *lights, s16 n);
extern MATRIX D_80058E20;          /* no rotation */
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void GsSetLightMatrix();
extern void func_80032908();

#ifdef NON_MATCHING
/* Draw the model of the course shown */
void func_80069350(ShGsOT *ot, s32 *pos, s16 *rot) {
    s32 k = D_8007C1B0 - D_8007C1BC;
    MATRIX m;

    s_main_sel_80069814((struct S80069814 *)D_8007C1C8[k], 4);
    m = D_80058E20;
    RotMatrix((SVECTOR *)rot, &m);
    TransMatrix(&m, (VECTOR *)pos);
    D_8007C1C4[k].coord = m;
    D_8007C1C4[k].flg = 0;
    GsGetLs(&D_8007C1C4[k], &m);
    GsSetLsMatrix(&m);
    GsSetLightMatrix(&m);
    func_80032908(&D_8007C1C0[k], &ot[GsGetActiveBuff()], 1, 0x1F800000);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80069350);
#endif

extern s16 D_8007ACA4;             /* step of the fade, 5 = over */
extern u16 D_8007C3C0[512];        /* the palette as it is */
extern u16 D_8007C7C0[512];        /* and on its way */

#ifdef NON_MATCHING
/* Fade the palette at (0x300, 0x1C6) from its own colours to a dark green, or
   back (way 1), in five calls. Returns way, 0 at the end */
s16 func_80069534(s16 way) {
    RECT area;
    s32 n, i, c;

    area.x = 0x300;
    area.y = 0x1C6;
    area.w = 0x100;
    area.h = 1;
    if (D_8007ACA4 == 5) {
        StoreImage(&area, (u_long *)D_8007C3C0);
        DrawSync(0);
        D_8007ACA4 = 0;
    }
    n = way == 1 ? 4 - D_8007ACA4 : D_8007ACA4;
    for (i = 0; i < 512; i++) {
        c = D_8007C3C0[i];
        if (c != 0) {
            c = ((c & 0x1F) * (4 - n) / 4) | (((c >> 5 & 0x1F) * (4 - n) + 16 * n) / 4 << 5) |
                ((c >> 10 & 0x1F) * (4 - n) / 4 << 10);
        }
        D_8007C7C0[i] = c;
    }
    if (++D_8007ACA4 >= 5) {
        LoadImage(&area, (u_long *)D_8007C3C0);
        return 0;
    }
    LoadImage(&area, (u_long *)D_8007C7C0);
    return way;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80069534);
#endif

#include "ovl/shared/s_main_sel_80069814.c"

extern s16 D_8007CC6C[2];      /* the number (+ 1) to go back to from a board with a sign */
extern s16 D_8007CBC0[4];      /* how far the board in the menu has turned */
void *s_main_sel_8006E608(ShGsOT *ot, void *p, s16 sel);
void *func_8006E9E0(ShGsOT *ot, void *p, s32 x, s32 y, s16 state);
void *func_8006F934(ShGsOT *ot, void *p, s16 player, s32 x, s32 y, s16 state, s16 kind);
void *func_8006FBF8(ShGsOT *ot, void *p, s16 player, s32 x, s32 y, s16 state, s16 type);
void func_8006EFE4(ShGsOT *ot, s16 shade, s16 n, s16 player, s32 *pos, s16 *spin, s16 *tilt);

#ifdef NON_MATCHING
/* A choice of board is 4 * style + TYPE (3: the board with a sign, when it has
   been won). The board itself: 6 * style + number, 18 + style with a sign, 23 the
   player's own */
static s32 _no_sign(s32 k) {
    return (k & 3) == 3 && !((g_Setup->unk3A >> (k >> 2)) & 1);
}

/* With L1 held, left and right change the board in the menu itself */
static void _quick_board(s16 player, s32 press) {
    s16 *v = g_Setup->sel[player].v;
    s16 *before = &D_8007CC6C[player];
    s32 n = g_Setup->mode == 7 ? 4 : 12; /* half pipe: only the first style */
    s32 k = v[1];
    s32 style;

    if (v[0] >= 5) {
        return; /* he has his own */
    }
    if (press & 0x8000) {
        Sound_PlayEffect(3, 0x7F, 0);
        if (--k < 0) {
            k += n;
        }
        if (_no_sign(k)) {
            k--;
        }
    } else if (press & 0x2000) {
        Sound_PlayEffect(3, 0x7F, 0);
        if (++k >= n) {
            k -= n;
        }
        if (_no_sign(k) && ++k >= n) {
            k = 0;
        }
    }
    style = k >> 2;
    if ((k & 3) == 3) {
        if (*before == 0) {
            *before = v[4] % 6 + 1;
        }
        v[4] = style + 18;
    } else if (*before != 0) {
        v[4] = *before + style * 6 - 1;
        *before = 0;
    } else {
        v[4] = v[4] % 6 + style * 6;
    }
    v[1] = k;
}
#endif

#ifdef NON_MATCHING
/* The board part of the menu (item 3). State: 8 alone in front, 10 bright, 11 dark,
   | 0x3000 bright without a jump */
void *func_800698C8(ShGsOT *ot, void *p, s16 state) {
    Sel5 *sel = g_Setup->sel;
    s32 word = state;
    s32 pos[3];
    s16 tilt[4];
    s32 on;

    if (g_Setup->mode == 3) {
        if (((sd_main_sel_8007CDA6 | sd_main_sel_8007CDA8) & 8) && (state & 0xF) == 3) {
            _quick_board(0, sd_main_sel_8007CDAE);
            _quick_board(1, sd_main_sel_8007CDB0);
        }
    } else if ((sd_main_sel_8007CDA6 & 8) && state == 3 && (sd_main_sel_8007CDAE & 0xA000)) {
        _quick_board(0, sd_main_sel_8007CDAE);
    }
    pos[0] = 0x900;
    pos[1] = 0x140;
    pos[2] = 0x31A0;
    tilt[0] = tilt[1] = 0;
    tilt[2] = 0x200;

    if (state & 0x3000) {
        if ((state & 0xF) == 3) {
            word = 10;
        }
    } else if (state == 8) {
        word = 10;
        state = 11;
    }
    p = func_8006E9E0(ot, p, 0xC6, 0x43, word);
    if (g_Setup->mode == 3) {
        on = (state & 0xF) == 3;
        p = func_8006F934(ot, p, 0, 0x114, 0x6B, on ? 10 : 11, sel[0].v[1] & 3);
        p = func_8006F934(ot, p, 1, 0x114, 0x8B, on ? 10 : 11, sel[1].v[1] & 3);
        p = func_8006FBF8(ot, p, 0, 0xF3, 0x6C, on ? 10 : 11, sel[0].v[1] >> 2);
        p = func_8006FBF8(ot, p, 1, 0xF3, 0x8B, on ? 10 : 11, sel[1].v[1] >> 2);
        p = func_8005CB70(ot, p, 0xD2, 0x5E, on ? 10 : 11, 0, on);
        p = func_8005CB70(ot, p, 0xD2, 0x78, on ? 10 : 11, 1, on);
    } else {
        p = func_8006F934(ot, p, 0, 0x114, 0x8B, state, sel[0].v[1] & 3);
        p = func_8006FBF8(ot, p, 0, 0xD2, 0x6C, state, sel[0].v[1] >> 2);
        func_8006EFE4(ot, state == 3 ? 0x7F : state == 11 ? 0x32 : 0x4C, sel[0].v[4], 0, pos, D_8007CBC0, tilt);
        if (state == 3) {
            D_8007CBC0[1] += 0x60;
        } else {
            D_8007CBC0[1] = 0;
        }
    }
    return s_main_sel_8006E608(ot, p, state);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800698C8);
#endif

extern s16 D_8007CCE4[4];      /* box of the word BOARD */
extern s16 D_8007CC64[2];      /* the boards being chosen: kind of both players, */
extern s16 D_8007CC68[2];      /* type */
extern POLY_FT4 *D_8007CBD0;
s32 func_8005D8C4(void);
s16 func_8006AF98(ShGsOT *ot, s16 player);
s16 func_8006CB9C(ShGsOT *ot, s16 player);

#ifdef NON_MATCHING
/* One frame's menu, and the word BOARD to fly over it */
static POLY_FT4 *_board_word(ShGsOT *ot, s16 state) {
    POLY_FT4 *q = func_8005BF24(ot, D_80058ACC, state);

    D_80058ACC = (u32 *)(q + 1);
    _menu_pic(&D_8007CBD0, q, 1, 0x1C0, 0x100, 0x300, 0x1C3, 0x7F);
    q->u0 = q->u2 = 0;
    q->u1 = q->u3 = 0x77;
    q->v0 = q->v1 = 0x28;
    q->v2 = q->v3 = 0x47;
    return q;
}

static void _board_box(void) {
    D_8007CCE4[0] = 0x26;
    D_8007CCE4[1] = -0x35;
    D_8007CCE4[2] = 0x78;
    D_8007CCE4[3] = 0x20;
}
#endif

#ifdef NON_MATCHING
/* The board window from the menu and back: choose the kind (func_8006AF98), then
   the board (func_8006CB9C) */
void func_8006A660(ShGsOT *ot, s16 player) {
    s32 state, end;

    _board_box();
    D_8007CC64[0] = g_Setup->sel[0].v[1];
    D_8007CC68[0] = g_Setup->sel[0].v[4];
    D_8007CC64[1] = g_Setup->sel[1].v[1];
    D_8007CC68[1] = g_Setup->sel[1].v[4];
    do {
        end = func_8005D9B4(ot, D_8007CCE4, 0, 2, _board_word(ot, 11));
        func_8005BC48(ot);
    } while (!end);

    while (func_8006AF98(ot, player) != 0) {
        if (func_8006CB9C(ot, player) == 1) {
            g_Setup->sel[0].v[1] = D_8007CC64[0];
            g_Setup->sel[0].v[4] = D_8007CC68[0];
            g_Setup->sel[1].v[1] = D_8007CC64[1];
            g_Setup->sel[1].v[4] = D_8007CC68[1];
            break;
        }
    }

    state = 11;
    end = 0;
    _board_box();
    for (;;) {
        POLY_FT4 *q = _board_word(ot, state);

        if (!end) {
            end = func_8005D9B4(ot, D_8007CCE4, 1, 2, q);
        } else if (func_8005D8C4()) {
            func_8005BC48(ot);
            return;
        }
        func_8005BC48(ot);
        if (end) {
            state = 8;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006A660);
#endif

extern void *D_8007CC04[24];   /* models of the boards (21, 22 the sign, 23 the own one) */
extern s16 D_8007CBD4[24];     /* and how many faces they have */
extern s16 D_8007CC70[3];
extern s16 D_8007CC78[3][4][3]; /* boards of each kind and type: number and two gauges */
extern s16 D_8007CCC0[3][2];   /* where the gauges are, */
extern u8 D_8007CCCC[3][8];    /* their colours */
extern s16 D_8007CCEC[6][3];   /* places on the ring of the boards */
s16 func_800705F0(void *tmd, void *faces, s16 n);
s16 func_80070AB8(void *tmd, void *faces, s16 n);
s16 func_80070C8C(void *tmd, void *faces);

#ifdef NON_MATCHING
/* Get everything for the board window; file: words 1 to 4 say where the models
   are */
void func_8006AA78(u32 *file) {
    static const s16 ring[6][3] = {{0, 640, 10880}, {2048, 320, 12160},  {2048, 320, 13440},
                                   {0, 0, 14720},   {-2048, 320, 13440}, {-2048, 320, 12160}};
    static const s16 boards[3][4][3] = {{{1, 10, 10}, {1, 9, 9}, {2, 8, 8}, {4, 10, 10}},
                                        {{3, 6, 5}, {4, 5, 4}, {5, 4, 4}, {7, 6, 5}},
                                        {{6, 3, 2}, {7, 2, 2}, {8, 1, 1}, {9, 3, 2}}};
    static const s16 place[3][2] = {{220, 112}, {220, 158}, {220, 204}};
    static const u8 colour[3][2][3] = {{{0x40, 0x7F, 0x7F}, {0, 0, 0x7F}},
                                       {{0x60, 0x7F, 0x60}, {0, 0x7F, 0}},
                                       {{0xC0, 0x40, 0x40}, {0x7F, 0, 0}}};
    s32 i, k, n;

    for (i = 0; i < 6; i++) {
        for (n = 0; n < 3; n++) {
            D_8007CCEC[i][n] = ring[i][n];
        }
    }
    for (i = 0; i < 3; i++) {
        for (n = 0; n < 3; n++) {
            D_8007CCCC[i][n] = colour[i][0][n];
            D_8007CCCC[i][4 + n] = colour[i][1][n];
        }
        for (k = 0; k < 4; k++) {
            for (n = 0; n < 3; n++) {
                D_8007CC78[i][k][n] = boards[i][k][n];
            }
        }
        D_8007CCC0[i][0] = place[i][0];
        D_8007CCC0[i][1] = place[i][1];
        D_8007CC70[i] = i;
    }
    for (i = 0; i < 22; i++) {
        D_8007CC04[i] = func_8001F1A0(0x2300);
        D_8007CBD4[i] = func_800705F0(file + file[1], D_8007CC04[i], i);
    }
    D_8007CC04[21] = func_8001F1A0(0x1B80);
    D_8007CBD4[21] = func_80070AB8(file + file[2], D_8007CC04[21], 21);
    D_8007CC04[22] = func_8001F1A0(0x1B80);
    D_8007CBD4[22] = func_80070AB8(file + file[3], D_8007CC04[22], 22);
    i = g_Setup->mode;
    if ((i == 2 || i == 5 || i == 7 || i == 8) && g_Setup->unk4A != -1) {
        D_8007CC04[23] = func_8001F1A0(0x2300);
        D_8007CBD4[23] = func_80070C8C(file + file[4], D_8007CC04[23]);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006AA78);
#endif

void *func_8006EE24(ShGsOT *ot, void *p);
void *func_8006FEE4(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 n);
void *func_80070118(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 n);
void *func_800703CC(ShGsOT *ot, void *p, s32 x, s32 y, s16 state);
void *func_80070EEC(ShGsOT *ot, void *p, s16 state);

#ifdef NON_MATCHING
/* The modes in which the player may ride the board he has made */
static s32 _own_board_mode(void) {
    s32 mode = g_Setup->mode;

    return mode == 2 || mode == 5 || mode == 7 || mode == 8;
}

/* The three gauges of board k */
static void *_board_gauges(ShGsOT *ot, void *p, s16 *value) {
    s32 i;

    for (i = 0; i < 3; i++) {
        p = func_8005C8F0(ot, p, D_8007CCC0[i][0], D_8007CCC0[i][1], D_8007CC70[i]);
        p = func_8005C36C(ot, p, D_8007CCC0[i][0], D_8007CCC0[i][1], value[i], 1, D_8007CCCC[i]);
    }
    return p;
}

/* The word BOARD flying to its place over the window (back) or away */
static s32 _fly_board(ShGsOT *ot, void *p, s16 back) {
    POLY_FT4 *q = _fly_title(&D_8007CBD0, p, 0x1C3, 0x28, 0x77, 0x47);

    _set_box(D_8007CCE4, -0x90, -0x60, 0x78, 0x20);
    return func_8005D9B4(ot, D_8007CCE4, back, 2, q);
}

/* The list of TYPEs, the style (sliding: at x), the gauges and the boards */
static void *_type_list(ShGsOT *ot, void *p, s16 player, s32 x, s16 *value, s16 *spin, s16 *tilt) {
    s32 k = D_8007CC64[player], board = D_8007CC68[player];
    s32 style = k >> 2;
    s32 own = board == 23;
    s32 pos[3];
    s32 i, n;

    if (_own_board_mode() && g_Setup->unk4A == style) {
        p = func_800703CC(ot, p, 0x80, 0x5C, own ? 10 : 11);
    }
    for (i = 0; i < 4 && !_no_sign(style * 4 + i); i++) {
        p = func_8006FEE4(ot, p, 0x80, i * 0x16 + 0x72, i == (k & 3) && !own ? 10 : 11, i);
    }
    p = func_80070118(ot, p, x, 0x40, 10, style);
    p = _board_gauges(ot, p, value);
    for (i = 0; i < 6; i++) {
        pos[0] = D_8007CCEC[i][0];
        pos[1] = D_8007CCEC[i][1];
        pos[2] = D_8007CCEC[i][2];
        n = own ? 23 : (k & 3) == 3 ? style + 18 : (board + i) % 6 + style * 6;
        func_8006EFE4(ot, 0x32, n, player, pos, spin, tilt);
        if (n >= 18) {
            break; /* only one of these */
        }
    }
    return p;
}

/* One frame further: the boards turn, the gauges grow */
static void _type_step(s16 player, s16 *value, s16 *spin) {
    s32 k = D_8007CC64[player];
    s32 i, max;

    spin[1] += 0x60;
    for (i = 0; i < 3; i++) {
        max = D_8007CC78[k >> 2][k & 3][i] * 9;
        value[i] += 4;
        if (value[i] > max) {
            value[i] = max;
        }
    }
}
#endif

#ifdef NON_MATCHING
/* Choose the style (left and right) and the TYPE (up and down) of the board.
   Returns 1 chosen, 0 back */
s16 func_8006AF98(ShGsOT *ot, s16 player) {
    static const s16 speed[10] = {40, 60, 60, 80, 80, 60, 40, 30, 20, 10};
    s16 *kind = &D_8007CC64[player], *board = &D_8007CC68[player];
    s16 value[3] = {0, 0, 0};
    s16 spin[4] = {0, 0, 0}, tilt[4] = {0, 0, 0x100};
    s32 x = 0x68, way = 0, step = 0;
    s32 end, chosen, moved, press, k;
    void *p;

    for (end = 0;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        p = _type_list(ot, p, player, x, value, spin, tilt);
        if (!end) {
            end = _fly_board(ot, p, 1);
        } else {
            D_80058ACC = (u32 *)func_8006E9E0(ot, p, 0x10, 0x18, 10);
            if (func_8005D8C4()) {
                func_8005BC48(ot);
                break;
            }
        }
        func_8005BC48(ot);
        _type_step(player, value, spin);
    }

    for (;;) {
        func_8005D734();
        p = func_8005BF24(ot, D_80058ACC, 12);
        p = func_8006E9E0(ot, p, 0x10, 0x18, 10);
        if (way == 0 && g_Setup->mode != 7) {
            p = func_8005C108(ot, p, 0x50, 0x44, 0);
            p = func_8005C108(ot, p, 0xE0, 0x44, 1);
        }
        if (g_Setup->mode == 3) {
            p = func_8005CB70(ot, p, 0x10, 0x20, 10, player, 1);
        }
        D_80058ACC = (u32 *)_type_list(ot, p, player, x, value, spin, tilt);
        func_8005BC48(ot);
        _type_step(player, value, spin);
        if (way != 0) {
            x += way * speed[step++];
            if (step == 4) { /* out of sight: the next style from the other side */
                k = *kind + (x > 0 ? -4 : 4);
                k = k < 0 ? k + 12 : k >= 12 ? k - 12 : k;
                if (_no_sign(k)) {
                    k--;
                }
                if (*board == 23 && g_Setup->unk4A != k >> 2) {
                    k &= ~3;
                    *board = (k >> 2) * 6;
                }
                *kind = k;
                x = x > 0 ? -0x88 : 0x158;
                value[0] = value[1] = value[2] = 0;
            }
            if (step != 10) {
                continue;
            }
            way = 0;
            step = 0;
        }

        _use_pad(player);
        press = sd_main_sel_8007CDAE;
        k = *kind;
        if (press & 0x40) {
            Sound_PlayEffect(4, 0x7F, 0);
            if (*board == 23) {
                *kind = g_Setup->unk4C + g_Setup->unk4A * 4;
            } else if ((k & 3) == 3) {
                *board = (k >> 2) + 18;
            } else {
                *board = *board % 6 + (k >> 2) * 6;
            }
            chosen = 1;
            break;
        }
        if (press & 0x30) {
            Sound_PlayEffect(5, 0x7F, 0);
            chosen = 0;
            break;
        }
        moved = 0;
        if (g_Setup->mode != 7 && (press & 0xA000)) {
            Sound_PlayEffect(2, 0x7F, 0);
            way = press & 0x2000 ? -1 : 1;
        } else if (press & 0x4000) {
            if (*board == 23) { /* from the own board to the first TYPE */
                *kind = g_Setup->unk4A * 4;
                *board = g_Setup->unk4A * 6;
                moved = 1;
            } else if ((k & 3) != 3 && !_no_sign(k + 1)) {
                *kind = k + 1;
                moved = 1;
            }
        } else if (press & 0x1000) {
            if (k >> 2 == g_Setup->unk4A && (k & 3) == 0 && _own_board_mode()) {
                *kind = g_Setup->unk4C + g_Setup->unk4A * 4;
                *board = 23;
                moved = 1;
            } else if ((k & 3) != 0) {
                *kind = k - 1;
                moved = 1;
            }
        }
        if (moved) {
            Sound_PlayEffect(1, 0x7F, 0);
            value[0] = value[1] = value[2] = 0;
        }
    }

    for (;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        p = _type_list(ot, p, player, x, value, spin, tilt);
        end = _fly_board(ot, p, 0);
        func_8005BC48(ot);
        if (end) {
            return chosen;
        }
        _type_step(player, value, spin);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006AF98);
#endif

#ifdef NON_MATCHING
/* The chosen style and TYPE with its gauges, and the ring of boards (place[n]: board
   n of the style); the one in front has brightness shade */
static void *_board_ring(ShGsOT *ot, void *p, s16 player, s16 place[6][3], s32 shade, s16 *spin, s16 *tilt) {
    s32 k = D_8007CC64[player], board = D_8007CC68[player];
    s32 style = k >> 2;
    s16 value[3];
    s16 *at;
    s32 pos[3];
    s32 i, n;

    if (board == 23) {
        p = func_800703CC(ot, p, 0x20, 0x58, 10);
    } else {
        p = func_8006FEE4(ot, p, 0x20, 0x58, 10, k & 3);
    }
    p = func_80070118(ot, p, 0x20, 0x40, 10, style);
    for (i = 0; i < 3; i++) {
        value[i] = D_8007CC78[style][k & 3][i] * 9;
    }
    p = _board_gauges(ot, p, value);
    for (i = 0; i < 6; i++) {
        if (board >= 18) {
            n = board == 23 ? 23 : style + 18;
            at = D_8007CCEC[0];
        } else {
            n = (board + i) % 6;
            at = place[n];
            n += style * 6;
        }
        pos[0] = at[0];
        pos[1] = at[1];
        pos[2] = at[2];
        func_8006EFE4(ot, i == 0 ? shade : 0x32, n, player, pos, spin, tilt);
        if (n >= 18) {
            break;
        }
    }
    return p;
}

/* The second word of the title, flying as word 5 */
static void *_design_word(ShGsOT *ot, void *p, s16 back) {
    POLY_FT4 *q = _menu_pic(&D_8007CBD0, p, 0, 0x240, 0x100, 0x360, 0x1C7, 0x7F);

    q->u0 = q->u2 = 0x50;
    q->u1 = q->u3 = 0xA0;
    q->v0 = q->v1 = 0;
    q->v2 = q->v3 = 0x18;
    _set_box(D_8007CCE4, -0x50, -0x58, 0x78, 0x20);
    func_8005D9B4(ot, D_8007CCE4, back, 5, q);
    return q + 1;
}
#endif

#ifdef NON_MATCHING
/* Choose the board out of the six of a style: left and right turn the ring. Returns
   1 chosen, 0 back */
s16 func_8006CB9C(ShGsOT *ot, s16 player) {
    static const s16 speed[10] = {6, 8, 10, 10, 13, 6, 4, 4, 2, 1};
    static const s16 to[2][6][3] = {
        {{-1, -1, 1}, {-1, 1, -1}, {0, 0, -1}, {1, 1, -1}, {1, -1, 1}, {0, 0, 1}},
        {{1, -1, 1}, {0, 0, 1}, {-1, -1, 1}, {-1, 1, -1}, {0, 0, -1}, {1, 1, -1}},
    };
    s16 *kind = &D_8007CC64[player], *board = &D_8007CC68[player];
    s16 place[6][3];
    s16 spin[4] = {0, 0, 0}, tilt[4] = {0, 0, 0x100};
    s32 way = 0, step = 0; /* way: 1 to the next board, 2 to the one before */
    s32 first = *board % 6;
    s32 i, k, end, chosen, style;
    void *p;

    for (i = 0; i < 6; i++) {
        for (k = 0; k < 3; k++) {
            place[(*board + i) % 6][k] = D_8007CCEC[i][k];
        }
    }
    for (end = 0;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        if (*board < 18) {
            p = func_80070EEC(ot, p, 10);
        }
        p = _board_ring(ot, p, player, place, 0x32, spin, tilt);
        if (!end) {
            end = _fly_board(ot, _design_word(ot, p, 1), 1);
        } else {
            p = func_8006E9E0(ot, p, 0x10, 0x18, 10);
            D_80058ACC = (u32 *)func_8006EE24(ot, p);
            if (func_8005D8C4()) {
                func_8005BC48(ot);
                break;
            }
        }
        func_8005BC48(ot);
        spin[1] += 0x60;
    }

    for (;;) {
        func_8005D734();
        p = D_80058ACC;
        if (*board < 18) {
            p = func_80070EEC(ot, p, 10);
        }
        p = func_8005BF24(ot, p, 12);
        p = func_8006E9E0(ot, p, 0x10, 0x18, 10);
        p = func_8006EE24(ot, p);
        if (way == 0 && *board < 18) {
            p = func_8005C108(ot, p, 0x78, 0x8C, 0);
            p = func_8005C108(ot, p, 0xB8, 0x8C, 1);
        }
        if (g_Setup->mode == 3) {
            p = func_8005CB70(ot, p, 0x10, 0x20, 10, player, 1);
        }
        D_80058ACC = (u32 *)_board_ring(ot, p, player, place, way == 0 ? 0x7F : 0x32, spin, tilt);
        func_8005BC48(ot);
        spin[1] += 0x60;
        if (way != 0) {
            for (i = 0; i < 6; i++) {
                s16 *at = place[(first + i) % 6];

                at[0] += speed[step] * to[way - 1][i][0] * 32;
                at[1] += speed[step] * to[way - 1][i][1] * 5;
                at[2] += speed[step] * to[way - 1][i][2] * 20;
            }
            if (++step == 10) {
                style = *kind >> 2;
                if (way == 1) {
                    if (++*board > style * 6 + 5) {
                        *board = style * 6;
                    }
                    first = (first + 1) % 6;
                } else {
                    if (--*board < style * 6) {
                        *board = style * 6 + 5;
                    }
                    first = (first + 5) % 6;
                }
                way = 0;
                step = 0;
            }
            continue;
        }
        _use_pad(player);
        if (sd_main_sel_8007CDAE & 0x40) {
            Sound_PlayEffect(4, 0x7F, 0);
            chosen = 1;
            break;
        }
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F, 0);
            chosen = 0;
            break;
        }
        if (*board < 18 && (sd_main_sel_8007CDAE & 0xA000)) {
            Sound_PlayEffect(3, 0x7F, 0);
            way = sd_main_sel_8007CDAE & 0x8000 ? 2 : 1;
        }
    }

    for (;;) {
        p = func_8005BF24(ot, D_80058ACC, 12);
        if (*board < 18) {
            p = func_80070EEC(ot, p, 10);
        }
        p = _board_ring(ot, p, player, place, 0x32, spin, tilt);
        end = _fly_board(ot, _design_word(ot, p, 0), 0);
        func_8005BC48(ot);
        if (end) {
            return chosen;
        }
        spin[1] += 0x60;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006CB9C);
#endif

#include "ovl/shared/s_main_sel_8006E608.c"

extern s16 D_8007CBC8;         /* the word BOARD: step of the jump, */
extern s16 D_8007CBCC;         /* frames since the last one */

#ifdef NON_MATCHING
/* The word BOARD. While chosen (state 3) it jumps forward every 31 frames */
void *func_8006E9E0(ShGsOT *ot, void *p, s32 x, s32 y, s16 state) {
    static const s16 grow[7] = {0, 0x14, 0x28, 0x14, 0x10, 0xC, 8};
    s32 on = state == 3 || state == 10;
    POLY_FT4 *q;
    s32 d;

    if (state == 3) {
        if (++D_8007CBC8 >= 7) {
            D_8007CBC8 = 6;
        }
        if (++D_8007CBCC >= 31) {
            D_8007CBCC = 0;
            D_8007CBC8 = 0;
        }
    } else {
        D_8007CBC8 = 0;
        D_8007CBCC = 0;
    }
    d = grow[D_8007CBC8];
    q = _menu_pic(&D_8007CBD0, p, 1, 0x1C0, 0x100, 0x300, 0x1C3, on ? 0x7F : state == 11 ? 0x32 : 0x4C);
    MENU_PIC(q, 0, 0x28, 0x77, 0x47, x - (d + 0xA0), y - (d + 0x78), x + d - 0x28, y + d - 0x58);
    return _menu_add(ot, q, on ? 0x1FF9 : 0x1FFB);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006E9E0);
#endif

#ifdef NON_MATCHING
/* The second word of the board window's title */
void *func_8006EE24(ShGsOT *ot, void *p) {
    POLY_FT4 *q = _menu_pic(&D_8007CBD0, p, 0, 0x240, 0x100, 0x360, 0x1C7, 0x7F);

    MENU_PIC(q, 0x50, 0, 0xA0, 0x18, -0x50, -0x58, 0, -0x40);
    return _menu_add(ot, q, 0x1FF8);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006EE24);
#endif

#ifdef NON_MATCHING
/* Faces ready to draw, with a packet for each of the two pictures */
typedef struct {
    POLY_FT4 q[2];
    SVECTOR v[4];
} MsQuad;
typedef struct {
    POLY_FT3 q[2];
    SVECTOR v[3];
} MsTri;

extern void RotTransSV();
extern void SetRotMatrix();
extern void SetTransMatrix();
extern s32 RotAverageNclip3();
extern s32 RotAverageNclip4();
extern MATRIX *RotMatrix();
extern MATRIX *TransMatrix();
extern void GsSetLsMatrix();
#endif

#ifdef NON_MATCHING
/* Draw board n at pos: turned by spin around itself, then by tilt. Boarders 5 and 6
   hold up a sign instead. shade in percent of 0x7F (0x7F itself: 0x75) */
void func_8006EFE4(ShGsOT *ot, s16 shade, s16 n, s16 player, s32 *pos, s16 *spin, s16 *tilt) {
    s32 buf = GsGetActiveBuff();
    s32 who = g_Setup->sel[player].v[0];
    s32 light = (shade == 0x7F ? 0x75 : shade) * 0x7F / 100;
    s32 zero[3] = {0, 0, 0};
    MATRIX turn, place;
    SVECTOR v[4];
    s32 flag, depth, z, seen, i, j;

    if (who == 5) {
        n = 21;
    }
    if (who == 6) {
        n = 22;
    }
    RotMatrix(spin, &turn);
    TransMatrix(&turn, zero);
    RotMatrix(tilt, &place);
    TransMatrix(&place, pos);
    for (i = 0; i < D_8007CBD4[n]; i++) {
        MsQuad *quad = (MsQuad *)D_8007CC04[n] + i;
        MsTri *tri = (MsTri *)D_8007CC04[n] + i;
        POLY_FT4 *q = &quad->q[buf];
        POLY_FT3 *t = &tri->q[buf];
        s32 three = who == 5 || who == 6;

        GsSetLsMatrix(&turn);
        for (j = 0; j < (three ? 3 : 4); j++) {
            RotTransSV(three ? &tri->v[j] : &quad->v[j], &v[j], &flag);
        }
        SetRotMatrix(&place);
        SetTransMatrix(&place);
        if (three) {
            seen = RotAverageNclip3(&v[0], &v[1], &v[2], &t->x0, &t->x1, &t->x2, &depth, &z, &flag);
        } else {
            seen = RotAverageNclip4(&v[0], &v[1], &v[2], &v[3], &q->x0, &q->x1, &q->x2, &q->x3, &depth, &z, &flag);
        }
        if (seen > 0 && z > 0) {
            if (three) {
                t->r0 = t->g0 = t->b0 = light;
                addPrim(&ot[buf].org[z >> 1], t);
            } else {
                q->r0 = q->g0 = q->b0 = light;
                addPrim(&ot[buf].org[z >> 1], q);
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006EFE4);
#endif

#ifdef NON_MATCHING
/* Brightness of a part of the board window */
static s32 _board_shade(s32 state) {
    return state == 3 || state == 10 ? 0x7F : state == 11 ? 0x32 : 0x4C;
}
#endif

#ifdef NON_MATCHING
/* The kind of the player's board in the menu, 32 x 16 */
void *func_8006F934(ShGsOT *ot, void *p, s16 player, s32 x, s32 y, s16 state, s16 kind) {
    static const u8 uv[4][2] = {{0x60, 0x70}, {0, 0x80}, {0x20, 0x80}, {0x40, 0x80}};
    POLY_FT4 *q;
    s32 u, v;

    if (g_Setup->sel[player].v[0] >= 5) {
        kind = 3;
    }
    u = uv[kind][0];
    v = uv[kind][1];
    q = _menu_pic(&D_8007CBD0, p, 0, 0x140, 0, 0x370, 0x1CF, state == 3 || state == 10 ? 0x7F : 0x4C);
    MENU_PIC(q, u, v, u + 0x20, v + 0x10, x - 0xA0, y - 0x78, x - 0x80, y - 0x68);
    return _menu_add(ot, q, 0x1FFA);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006F934);
#endif

#ifdef NON_MATCHING
/* And its type, 32 x 16 */
void *func_8006FBF8(ShGsOT *ot, void *p, s16 player, s32 x, s32 y, s16 state, s16 type) {
    static const u8 uv[5][2] = {{0, 0x70}, {0x40, 0x70}, {0x20, 0x70}, {0xE0, 0xB0}, {0xE0, 0xC0}};
    POLY_FT4 *q;
    s32 u, v;

    if (g_Setup->sel[player].v[0] == 5) {
        type = 3;
    }
    if (g_Setup->sel[player].v[0] == 6) {
        type = 4;
    }
    u = uv[type][0];
    v = uv[type][1];
    q = _menu_pic(&D_8007CBD0, p, 0, 0x140, 0, 0x370, 0x1CF, _board_shade(state));
    MENU_PIC(q, u, v, u + 0x1F, v + 0xF, x - 0xA0, y - 0x78, x - 0x80, y - 0x68);
    return _menu_add(ot, q, 15);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006FBF8);
#endif

#ifdef NON_MATCHING
/* TYPE-1 to TYPE-3, 64 x 16 */
void *func_8006FEE4(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 n) {
    POLY_FT4 *q = _menu_pic(&D_8007CBD0, p, 0, 0x140, 0x100, 0x3C0, 0x1C7, _board_shade(state));

    MENU_PIC(q, n * 64, 0xF0, n * 64 + 0x3F, 0xFF, x - 0xA0, y - 0x78, x - 0x60, y - 0x68);
    return _menu_add(ot, q, 5);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006FEE4);
#endif

#ifdef NON_MATCHING
/* FREESTYLE and the other two kinds of board, 112 x 24 */
void *func_80070118(ShGsOT *ot, void *p, s32 x, s32 y, s16 state, s16 n) {
    static const s16 t[3][3] = {{0x380, 0, 0xD0}, {0x3A0, 0, 0xE8}, {0x390, 0x70, 0xD0}};
    s32 u = t[n][1], v = t[n][2];
    POLY_FT4 *q = _menu_pic(&D_8007CBD0, p, 0, 0x240, 0x100, t[n][0], 0x1C7, _board_shade(state));

    MENU_PIC(q, u, v, u + 0x6F, v + 0x17, x - 0xA0, y - 0x78, x - 0x30, y - 0x60);
    return _menu_add(ot, q, 5);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80070118);
#endif

#ifdef NON_MATCHING
/* The word for the player's own board, 64 x 16 */
void *func_800703CC(ShGsOT *ot, void *p, s32 x, s32 y, s16 state) {
    POLY_FT4 *q = _menu_pic(&D_8007CBD0, p, 0, 0x180, 0, 0x340, 0x1D2, _board_shade(state));

    MENU_PIC(q, 0x80, 0xF0, 0xBF, 0xFF, x - 0xA0, y - 0x78, x - 0x60, y - 0x68);
    return _menu_add(ot, q, 5);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800703CC);
#endif

#ifdef NON_MATCHING
/* What ReadTMD gives of a model's face */
typedef struct {
    u32 id;
    u8 rgb[4][4];
    u16 tpage, clut;       /* 0x14 */
    u8 uv[4][2];           /* 0x18 */
    SVECTOR v[4];          /* 0x20 */
    SVECTOR n[4];
    u8 rest[0x20];
} MsTmdPrim;

extern s32 OpenTMD();
extern s32 ReadTMD();

static void _quad(MsQuad *f, MsTmdPrim *t, s32 code, s32 tpage, s32 clut, s32 du, s32 dv) {
    s32 i;
    POLY_FT4 *q;

    for (i = 0; i < 2; i++) {
        q = &f->q[i];
        setlen(q, 9);
        setcode(q, code);
        q->tpage = tpage;
        q->clut = clut;
        q->u0 = t->uv[0][0] + du;
        q->v0 = t->uv[0][1] + dv;
        q->u1 = t->uv[1][0] + du;
        q->v1 = t->uv[1][1] + dv;
        q->u2 = t->uv[2][0] + du;
        q->v2 = t->uv[2][1] + dv;
        q->u3 = t->uv[3][0] + du;
        q->v3 = t->uv[3][1] + dv;
    }
    for (i = 0; i < 4; i++) {
        f->v[i].vx = t->v[i].vx;
        f->v[i].vy = t->v[i].vy;
        f->v[i].vz = t->v[i].vz;
    }
}

static s32 _open_model(void *tmd) {
    s32 n = OpenTMD(tmd, 0);

    return n > 80 ? 80 : n;
}
#endif

#ifdef NON_MATCHING
/* The faces of a board from its model (at most 80) with the picture of board n.
   Returns how many */
s16 func_800705F0(void *tmd, void *faces, s16 n) {
    MsTmdPrim t;
    MsQuad *f = faces;
    s32 count = _open_model(tmd);
    s32 tpage = GetTPage(1, 0, n % 4 >= 2 ? 0x380 : 0x300, n < 16 ? 0 : 0x100);
    s32 clut = GetClut(0x300, n + 0x1EB);
    s32 i;

    for (i = 0; i < count && ReadTMD(&t) != 0; i++, f++) {
        _quad(f, &t, 0x2C, tpage, clut, n % 2 * 128, n % 16 / 4 * 64);
    }
    return count;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800705F0);
#endif

#ifdef NON_MATCHING
/* The same for a model of triangles with its own pictures */
s16 func_80070AB8(void *tmd, void *faces, s16 n) {
    MsTmdPrim t;
    MsTri *f = faces;
    POLY_FT3 *q;
    s32 count = _open_model(tmd);
    s32 i, k;

    for (i = 0; i < count && ReadTMD(&t) != 0; i++, f++) {
        for (k = 0; k < 2; k++) {
            q = &f->q[k];
            setlen(q, 7);
            setcode(q, 0x24);
            q->tpage = t.tpage;
            q->clut = t.clut;
            q->u0 = t.uv[0][0];
            q->v0 = t.uv[0][1];
            q->u1 = t.uv[1][0];
            q->v1 = t.uv[1][1];
            q->u2 = t.uv[2][0];
            q->v2 = t.uv[2][1];
        }
        for (k = 0; k < 3; k++) {
            f->v[k].vx = t.v[k].vx;
            f->v[k].vy = t.v[k].vy;
            f->v[k].vz = t.v[k].vz;
        }
    }
    return count;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80070AB8);
#endif

#ifdef NON_MATCHING
/* And for the player's own board: its first 12 faces are half transparent */
s16 func_80070C8C(void *tmd, void *faces) {
    MsTmdPrim t;
    MsQuad *f = faces;
    s32 count = _open_model(tmd);
    s32 i;

    for (i = 0; i < count && ReadTMD(&t) != 0; i++, f++) {
        _quad(f, &t, i < 12 ? 0x2E : 0x2C, t.tpage, t.clut, 0, 0);
    }
    return count;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80070C8C);
#endif

void *func_80070EEC(ShGsOT *ot, void *p, s16 state);

#ifdef NON_MATCHING
/* The frame around the board in front, 128 x 64 */
void *func_80070EEC(ShGsOT *ot, void *p, s16 state) {
    POLY_FT4 *q = _menu_pic(&D_8007CBD0, p, 1, 0x1C0, 0x100, 0x300, 0x1D5, _board_shade(state));

    MENU_PIC(q, 0, 0x48, 0x7F, 0x87, 0x10, -0x68, 0x90, -0x28);
    return _menu_add(ot, q, 5);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80070EEC);
#endif

extern POLY_FT4 *D_8007CD34;
extern s16 D_8007CD38[4];      /* box of the word OPTION */
extern s16 D_8007CD40;         /* GHOST in the options: 0 load, 1 save, 2 replay */
void *func_80072368(ShGsOT *ot, void *p, s16 state, s32 x, s32 y);
void *func_80072D00(ShGsOT *ot, void *p, s16 state);
s16 func_800733FC(s16 state);
void func_80073980(ShGsOT *ot, s16 save);

#ifdef NON_MATCHING
/* The word OPTION flying from the menu to the window (to = 1) or back to its place */
static s32 _fly_option(ShGsOT *ot, void *p, s16 back) {
    POLY_FT4 *q = _menu_pic(&D_8007CD34, p, 0, 0x1C0, 0x100, 0x310, 0x1C7, 0x7F);

    q->u0 = q->u2 = 0x90;
    q->u1 = q->u3 = 0xFF;
    q->v0 = q->v1 = 0x90;
    q->v2 = q->v3 = 0xBF;
    D_80058ACC = (u32 *)(q + 1);
    return func_8005D9B4(ot, D_8007CD38, back, 3, q);
}
#endif

#ifdef NON_MATCHING
/* The option window from the menu and back. Returns 1 to show the ghost's race
   (replay), 0 back to the menu */
s16 func_80071110(ShGsOT *ot) {
    static const s16 arrow[4][2] = {{8, 62}, {168, 62}, {8, 118}, {168, 118}};
    s32 state = 0, menu, end;
    void *p;

    _set_box(D_8007CD38, 0x2D, -0x70, 0x70, 0x30);
    do {
        end = _fly_option(ot, func_8005BF24(ot, D_80058ACC, 11), 0);
        func_8005BC48(ot);
    } while (!end);
    _set_box(D_8007CD38, -0x98, -0x70, 0x70, 0x30);
    for (end = 0;;) {
        p = func_80072D00(ot, D_80058ACC, 4);
        if (!end) {
            end = _fly_option(ot, p, 1);
        } else {
            D_80058ACC = (u32 *)func_80072368(ot, p, 9, 8, 8);
            if (func_8005D8C4()) {
                func_8005BC48(ot);
                break;
            }
        }
        func_8005BC48(ot);
    }

    do {
        func_8005D734();
        p = func_80072368(ot, D_80058ACC, 9, 8, 8);
        p = func_80072D00(ot, p, state);
        if (!(state & 0x100)) {
            p = func_8005C108(ot, p, arrow[state][0], arrow[state][1], 1);
        }
        D_80058ACC = (u32 *)p;
        func_8005BC48(ot);
        _use_both_pads();
        state = func_800733FC(state);
        if (state == -3) {
            func_80073980(ot, D_8007CD40);
            state = 0x102;
        }
        if (state == -2) {
            return 1;
        }
    } while (state != -1);

    do {
        end = _fly_option(ot, func_80072D00(ot, D_80058ACC, 4), 0);
        func_8005BC48(ot);
    } while (!end);
    menu = 11;
    _set_box(D_8007CD38, 0x2D, -0x70, 0x70, 0x30);
    for (end = 0;;) {
        p = func_8005BF24(ot, D_80058ACC, menu);
        if (!end) {
            end = _fly_option(ot, p, 1);
        } else {
            D_80058ACC = (u32 *)p;
            if (func_8005D8C4()) {
                func_8005BC48(ot);
                return 0;
            }
        }
        func_8005BC48(ot);
        if (end) {
            menu = 9;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80071110);
#endif

void *func_80071CEC(ShGsOT *ot, void *p, s16 state);
void *func_80072368(ShGsOT *ot, void *p, s16 state, s32 x, s32 y);
void *func_800727A0(ShGsOT *ot, void *p, s16 state);

#ifdef NON_MATCHING
/* The music part of the menu (item 5; state 13: its window is open). With L1 held,
   left and right change the piece */
void *func_800718B0(ShGsOT *ot, void *p, s16 state) {
    s32 mode = g_Setup->mode;
    s32 press = sd_main_sel_8007CDAE;
    s32 held = sd_main_sel_8007CDA6;

    if (mode == 3) {
        press |= sd_main_sel_8007CDB0;
        held |= sd_main_sel_8007CDA8;
    }
    if (mode >= 2 && mode <= 4 && (held & 8) && (state & 0xF) == 5) {
        if (press & 0x2000) {
            if (g_Setup->unk16 < 10) {
                g_Setup->unk16++;
                Sound_PlayEffect(3, 0x7F, 0);
            }
        } else if (press & 0x8000) {
            if (g_Setup->unk16 > 0) {
                g_Setup->unk16--;
                Sound_PlayEffect(3, 0x7F, 0);
            }
        }
    }
    if ((state & 0xF) == 13) {
        state = 5;
    }
    p = func_80071CEC(ot, p, state);
    p = func_80072368(ot, p, state, 0xCD, 8);
    return func_800727A0(ot, p, state);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800718B0);
#endif

extern void Music_Stop();       /* music: stop */
extern void Music_Play();       /* music: play */

#ifdef NON_MATCHING
/* Choose the music: left and right, the first cross plays it, the second one (or
   cross on the last entry) takes it, back leaves the old one */
void func_80071A94(ShGsOT *ot) {
    s16 *piece = &g_Setup->unk16;
    s32 old = *piece;
    s32 heard = 0;
    s32 mode = g_Setup->mode;
    void *p;

    if (mode < 2 || mode > 4) {
        return;
    }
    Music_Stop();
    for (;;) {
        func_8005D734();
        p = func_8005BF24(ot, D_80058ACC, 13);
        if (*piece != 10) {
            p = func_8005C108(ot, p, 0xEC, 0xBC, 1);
        }
        if (*piece != 0) {
            p = func_8005C108(ot, p, 0x4C, 0xBC, 0);
        }
        D_80058ACC = (u32 *)p;
        func_8005BC48(ot);
        _use_both_pads();
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F, 0);
            *piece = old;
            break;
        }
        if (sd_main_sel_8007CDAE & 0x40) {
            Sound_PlayEffect(4, 0x7F, 0);
            if (heard || *piece == 10) {
                break;
            }
            heard = 1;
            Music_Play(*piece + 4, 2);
        }
        if (sd_main_sel_8007CDAE & 0x8000) {
            if (*piece != 0) {
                --*piece;
                Sound_PlayEffect(3, 0x7F, 0);
            }
            heard = 0;
        } else if (sd_main_sel_8007CDAE & 0x2000) {
            if (*piece != 10) {
                ++*piece;
                Sound_PlayEffect(3, 0x7F, 0);
            }
            heard = 0;
        }
    }
    Music_Play(3, 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80071A94);
#endif

extern s16 D_8007CD10, D_8007CD14; /* START: step of the jump, frames since the last */
extern s16 D_8007CD18, D_8007CD1C; /* the same of OPTION */
extern s16 D_8007CD20, D_8007CD24; /* and of the music */
extern char D_8007ACA8[][2][13];   /* names of the pieces of music, two lines */

#ifdef NON_MATCHING
/* The part of the menu that is chosen jumps forward every 31 frames. Returns how
   far its edges are out */
static s32 _jump(s32 on, s16 *step, s16 *wait) {
    static const s16 grow[8] = {0, 15, 30, 20, 16, 12, 8, 0};

    if (on) {
        if (++*step >= 8) {
            *step = 7;
        }
        if (++*wait >= 31) {
            *wait = 0;
            *step = 0;
        }
    } else {
        *step = 0;
        *wait = 0;
    }
    return grow[*step];
}
#endif

#ifdef NON_MATCHING
/* The START part of the menu (item 4): the word over its sign */
void *func_80071CEC(ShGsOT *ot, void *p, s16 state) {
    s32 on = state == 4;
    s32 shade = on ? 0x7F : state == 11 ? 0x32 : 0x4C;
    s32 d = _jump(on, &D_8007CD10, &D_8007CD14);
    POLY_FT4 *q = _menu_pic(&D_8007CD34, p, 0, 0x240, 0x100, 0x300, 0x1CF, shade);

    setSemiTrans(q, !on);
    MENU_PIC(q, 0x90, 0x48, 0xCF, 0x77, -0x8C - d, 0x26 - d, d - 0x4C, d + 0x56);
    q = _menu_pic(&D_8007CD34, _menu_add(ot, q, on ? 0x1FFB : 0x1FFC), 0, 0x240, 0x100, 0x370, 0x1C7, shade);
    setSemiTrans(q, !on);
    MENU_PIC(q, 0x50, 0x48, 0x90, 0x78, -0x8C, 0x26, -0x4C, 0x56);
    return _menu_add(ot, q, on ? 0x1FFB : 0x1FFC);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80071CEC);
#endif

#ifdef NON_MATCHING
/* The word OPTION (item 1; state 9: in its window); only the races have one */
void *func_80072368(ShGsOT *ot, void *p, s16 state, s32 x, s32 y) {
    s32 on = state == 1 || state == 9;
    s32 mode = g_Setup->mode;
    POLY_FT4 *q;
    s32 d;

    if (mode < 2 || mode > 4) {
        return p;
    }
    d = _jump(state == 1, &D_8007CD18, &D_8007CD1C);
    q = _menu_pic(&D_8007CD34, p, 0, 0x1C0, 0x100, 0x310, 0x1C7, on ? 0x7F : state == 11 ? 0x32 : 0x4C);
    MENU_PIC(q, 0x90, 0x90, 0xFF, 0xBF, x - d - 0xA0, y - d - 0x78, x + d - 0x30, y + d - 0x48);
    return _menu_add(ot, q, on ? 0x1FFA : 0x1FFE);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80072368);
#endif

#ifdef NON_MATCHING
/* The music part of the menu with the name of the piece. Where there is nothing to
   choose the piece is set here */
void *func_800727A0(ShGsOT *ot, void *p, s16 state) {
    s32 on = state == 5;
    POLY_FT4 *q;
    char (*name)[13];
    s32 d;

    switch (g_Setup->mode) {
    case 0: g_Setup->unk16 = g_Setup->unk14; break;
    case 5: g_Setup->unk16 = 11; break;
    case 7: g_Setup->unk16 = 13; break;
    case 8: g_Setup->unk16 = 12; break;
    }
    d = _jump(on, &D_8007CD20, &D_8007CD24);
    q = _menu_pic(&D_8007CD34, p, 0, 0x1C0, 0x100, 0x300, 0x1C7, on ? 0x7F : state == 11 ? 0x32 : 0x4C);
    MENU_PIC(q, 0, 0x90, 0x8F, 0xBF, -0x3C - d, 0x34 - d, d + 0x54, d + 0x64);
    p = _menu_add(ot, q, on ? 0x1FFB : 0x1FFC);
    name = D_8007ACA8[g_Setup->unk16];
    if (name[1][0] == 0) {
        return func_8005E3F0(ot, p, name[0], 0x70, 0xBE, on, 0);
    }
    p = func_8005E3F0(ot, p, name[0], 0x70, 0xB6, on, 0);
    return func_8005E3F0(ot, p, name[1], 0x70, 0xC6, on, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800727A0);
#endif

#ifdef NON_MATCHING
/* Options 0 ghost car, 1 rules, 2 ghost data, 3 handicap: a race alone has no 1
   and 3, one against somebody no 0 and 2 */
static s32 _no_option(s32 n) {
    s32 two = g_Setup->mode == 3 || g_Setup->mode == 4;

    return two ? n == 0 || n == 2 : n == 1 || n == 3;
}
#endif

#ifdef NON_MATCHING
/* The texts of the option window. state: the option (0-3), | 0x100 being changed,
   | 0x400 choosing the place on the memory card (0x1000 DATA1, 0x2000 DATA2); 4:
   none. The other options are then dark */
void *func_80072D00(ShGsOT *ot, void *p, s16 state) {
    static const char name[4][9] = {"GHOST", "RULES", "GHOST", "HANDICAP"};
    static const char choice[4][4][7] = {
        {"OFF", "ON"}, {"BOOST", "TIME", "TRICK", "TOTAL"}, {"LOAD", "SAVE", "REPLAY"}, {"OFF", "ON"}};
    static const s16 count[4] = {2, 4, 3, 2};
    static const s16 at[4][2] = {{32, 64}, {192, 64}, {32, 120}, {192, 120}};
    static const s16 to[4][4][2] = {{{12, 16}, {76, 16}},
                                    {{12, 16}, {76, 16}, {12, 32}, {76, 32}},
                                    {{0, 16}, {48, 16}, {96, 16}},
                                    {{12, 16}, {76, 16}}};
    s32 now[4];
    s32 i, k, away;

    if (D_8007CD40 < 0 || D_8007CD40 >= 3) {
        D_8007CD40 = 0;
    }
    now[0] = g_Setup->unk20 != 0;
    now[1] = g_Setup->unk1C;
    now[2] = D_8007CD40;
    now[3] = g_Setup->unk1E != 0;
    for (i = 0; i < 4; i++) {
        away = (state & 0x500) && i != (state & 0xF);
        p = func_8005E3F0(ot, p, (char *)name[i], at[i][0], at[i][1], away ? 2 : _no_option(i) ? 0 : 1, 1);
        for (k = 0; k < count[i]; k++) {
            p = func_8005E3F0(ot, p, (char *)choice[i][k], at[i][0] + to[i][k][0], at[i][1] + to[i][k][1],
                              away ? 2 : k != now[i] || _no_option(i) ? 0 : 1, 1);
        }
    }
    if (state & 0x400) {
        p = func_8005E3F0(ot, p, "DATA1", at[2][0], at[2][1] + 40, state & 0x1000 ? 3 : 0, 1);
        p = func_8005E3F0(ot, p, "DATA2", at[2][0], at[2][1] + 64, state & 0x1000 ? 0 : 5, 1);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80072D00);
#endif

#ifdef NON_MATCHING
/* A frame's buttons in the option window. Returns the new state (func_80072D00), -1
   back to the menu, -2 show the ghost's race, -3 to the memory card */
s16 func_800733FC(s16 state) {
    s32 press = sd_main_sel_8007CDAE;
    s32 open = state & 0x100;
    s32 n = state & 0xF;
    s16 *v;

    if (press & 0x30) {
        Sound_PlayEffect(open ? 4 : 5, 0x7F, 0);
        return open ? n : state & 0x400 ? n | 0x100 : -1;
    }
    if (press & 0x40) {
        if (!open) {
            if (_no_option(state)) {
                Sound_PlayEffect(6, 0x7F, 0);
                return state;
            }
            Sound_PlayEffect(4, 0x7F, 0);
            return state | 0x100;
        }
        if (n != 2) {
            Sound_PlayEffect(4, 0x7F, 0);
            return n;
        }
        if (D_8007CD40 == 0 || D_8007CD40 == 1) {
            return -3;
        }
        if (D_8007CD40 != 2) {
            return n;
        }
        if (*D_8007CDA0 == 0) {
            Sound_PlayEffect(6, 0x7F, 0);
            return n | 0x100;
        }
        Sound_PlayEffect(4, 0x7F, 0);
        return -2;
    }
    if (press & 0x5000) { /* up and down */
        s32 down = !(press & 0x1000);

        if (open) {
            if (n == 1 && (g_Setup->unk1C >= 2) != down) {
                Sound_PlayEffect(3, 0x7F, 0);
                g_Setup->unk1C += down ? 2 : -2;
            }
        } else if (state & 0x400) {
            if (state & (down ? 0x1000 : 0x2000)) {
                Sound_PlayEffect(3, 0x7F, 0);
                state = (state & 0xFFF) | (down ? 0x2000 : 0x1000);
            }
        } else if ((state >= 2) != down) {
            Sound_PlayEffect(3, 0x7F, 0);
            state += down ? 2 : -2;
        }
        return state;
    }
    if (press & 0xA000) { /* left and right */
        s32 right = !(press & 0x8000);
        s32 ok = 0;

        if (!open) {
            if (!(state & 0x400) && (state & 1) != right) {
                Sound_PlayEffect(3, 0x7F, 0);
                state += right ? 1 : -1;
            }
            return state;
        }
        switch (n) {
        case 0:
            v = &g_Setup->unk20;
            ok = (*v != 0) != right;
            break;
        case 1:
            v = &g_Setup->unk1C;
            ok = (*v & 1) != right;
            break;
        case 2:
            v = &D_8007CD40;
            ok = right ? *v < 2 : *v > 0;
            break;
        case 3:
            v = &g_Setup->unk1E;
            ok = (*v != 0) != right;
            break;
        }
        if (ok) {
            Sound_PlayEffect(3, 0x7F, 0);
            *v += right ? 1 : -1;
        }
    }
    return state;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800733FC);
#endif

extern u16 D_8007CD44;         /* which of the two ghosts are on the card */
extern s16 D_8007CD28;         /* frames "save successful" has been on the screen */
extern s16 D_8007CD2C;         /* frames the message has been readable (up to 3) */
extern s16 D_8007CD30;         /* frames its box has been opening (up to 5) */
/* What the card says of a ghost */
typedef struct {
    u8 unk0[8];
    s8 mirror;
    u8 course;
    s16 who;
    s16 kind;              /* of the board: 4 * style + TYPE */
    s16 unkE;
} MsGhost;
extern MsGhost D_8007CD48[2];
void *func_80073C78(ShGsOT *ot, void *p, s16 *state, s16 slot);
void *func_8007467C(ShGsOT *ot, void *p, s16 slot);

#ifdef NON_MATCHING
/* Load (save 0) or save (1) the ghost: choose one of the two places on the card */
void func_80073980(ShGsOT *ot, s16 save) {
    static const s16 arrow[2][2] = {{8, 158}, {8, 182}};
    s16 state = 2; /* of the memory card (func_80073C78): 0 ready, 1 end */
    s32 text = 0x1102;
    s32 slot = 0;
    s32 second;
    void *p;

    if (save == 1 && *D_8007CDA0 == 0) {
        state = 8;
    }
    do {
        func_8005D734();
        p = D_80058ACC;
        if (state != 0) {
            p = func_80073C78(ot, p, &state, slot);
        }
        p = func_80072368(ot, p, 9, 8, 8);
        p = func_80072D00(ot, p, text);
        if (text & 0x400) {
            second = !(text & 0x1000);
            p = func_8005C108(ot, p, arrow[second][0], arrow[second][1], 1);
            p = func_8007467C(ot, p, second + 1);
        }
        D_80058ACC = (u32 *)p;
        func_8005BC48(ot);
        if (state != 0) {
            continue;
        }
        text |= 0x400;
        second = !(text & 0x1000);
        if (sd_main_sel_8007CDAE & 0x30) {
            Sound_PlayEffect(5, 0x7F, 0);
            return;
        }
        if (sd_main_sel_8007CDAE & 0x40) {
            s32 there = D_8007CD44 & (second + 1);

            if (save == 0 && !there) {
                Sound_PlayEffect(6, 0x7F, 0);
            } else if (save == 0 || save == 1) {
                Sound_PlayEffect(4, 0x7F, 0);
                slot = second;
                state = save == 0 ? 3 : there ? 7 : 4;
            }
        } else if ((sd_main_sel_8007CDAE & 0x1000) && second) {
            Sound_PlayEffect(3, 0x7F, 0);
            text = (text & 0xFFF) | 0x1000;
        } else if (!(sd_main_sel_8007CDAE & 0x1000) && (sd_main_sel_8007CDAE & 0x4000) && !second) {
            Sound_PlayEffect(3, 0x7F, 0);
            text = (text & 0xFFF) | 0x2000;
        }
    } while (state != 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80073980);
#endif

extern s32 func_80017DE8(void);                        /* format the card */
extern s32 func_80019748(u32 slot, u8 *data, s32 size); /* save a ghost */
extern s32 func_8001A410(u8 *buf);                     /* look at both ghosts */
extern s32 func_8001A6B8(s32 slot, u8 *out);           /* load a ghost */
void *s_main_sel_8007438C(ShGsOT *ot, void *p, s32 x, s32 y, s16 button);

#ifdef NON_MATCHING
/* The memory card: the message for *state in an opening box, and when it can be read
   what is to be done. States: 2 look at the card, 3 load, 4 save, 5 format, 6 format?,
   7 write over?, 8 no data, 9 saved; -1 no card, -2 not formatted, -3 full, -4 and
   -6 error. Next state 0: ready, 1: end */
void *func_80073C78(ShGsOT *ot, void *p, s16 *state, s16 slot) {
    /* ask: 1 OK / CANCEL, 2 any button */
    static const struct { char *text; s32 ask; } message[16] = {
        /* -6 */ {"            Card error!            ", 2},
        /* -5 */ {0, 0},
        /* -4 */ {"            Card error!            ", 2},
        /* -3 */ {"Not enough Memory blocks available.", 2},
        /* -2 */ {"   Memory Card is not formatted.   ", 2},
        /* -1 */ {"      No Memory Card detected.     ", 2},
        {0, 0},
        {0, 0},
        /* 2 */ {"        Checking Memory Card.      ", 0},
        /* 3 */ {"            Now loading!           ", 0},
        /* 4 */ {"            Now saving!            ", 0},
        /* 5 */ {"          Now formatting!          ", 0},
        /* 6 */ {"       Do you wish to format?      ", 1},
        /* 7 */ {"          Over Write OK?           ", 1},
        /* 8 */ {"              No data!             ", 2},
        /* 9 */ {"          Save Successful!         ", 0},
    };
    s32 n = *state + 6;
    s32 press = sd_main_sel_8007CDAE;
    s32 next = *state; /* a new one closes the box */
    POLY_F4 *q;
    s32 w, h, r;

    if (D_8007CD30 < 5) {
        D_8007CD30++;
        D_8007CD2C = 0;
    } else {
        if (n >= 0 && n < 16 && message[n].text) {
            p = func_8005E3F0(ot, p, message[n].text, 0x14, 0x6B, 1, 1);
            if (message[n].ask == 1) {
                p = func_8005E3F0(ot, p, "   OK    CANCEL", 0x54, 0x79, 1, 1);
                p = s_main_sel_8007438C(ot, p, 0x84, 0x77, 0x40);
                p = s_main_sel_8007438C(ot, p, 0xD4, 0x77, 0x30);
            } else if (message[n].ask == 2) {
                p = func_8005E3F0(ot, p, "          Hit any Button.          ", 0x14, 0x77, 1, 1);
            }
        }
        if (++D_8007CD2C >= 3) {
            D_8007CD2C = 3;
        }
    }
    q = p;
    setPolyF4(q);
    setSemiTrans(q, 1);
    setRGB0(q, 0x85, 0xBF, 0xDD);
    w = D_8007CD30 * 30;
    h = D_8007CD30 * 3;
    q->x0 = q->x2 = -w;
    q->x1 = q->x3 = w;
    q->y0 = q->y1 = -h;
    q->y2 = q->y3 = h;
    addPrim(&ot[GsGetActiveBuff()].org[5], q);
    p = q + 1;
    if (D_8007CD2C < 3) {
        return p;
    }

    switch (*state) {
    case 2:
        r = (s16)func_8001A410((u8 *)D_8007CD48);
        D_8007CD44 = r < 0 ? 0 : r;
        next = r == 0 ? (D_8007CD40 != 0 ? 0 : 8) : r > 0 ? 0 : r;
        break;
    case 3:
        next = (s16)func_8001A6B8(slot, (u8 *)D_8007CDA0);
        break;
    case 4:
        next = (s16)func_80019748(slot, (u8 *)D_8007CDA0, 0x3C90);
        if (next >= 0) {
            D_8007CD44 = func_8001A410((u8 *)D_8007CD48);
            D_8007CD28 = 0;
            next = 9;
        }
        break;
    case 9:
        if (++D_8007CD28 < 31) {
            return p;
        }
        next = 0;
        break;
    case 5:
        func_80017DE8();
        next = 2;
        break;
    case -2:
        if (press == 0) {
            return p;
        }
        next = 6;
        break;
    case 6:
    case 7:
        if (press & 0x30) {
            next = *state == 6 ? 1 : 0;
        } else if (press & 0x40) {
            next = *state == 6 ? 5 : 4;
        } else {
            return p;
        }
        break;
    case -6:
    case -4:
    case -3:
    case -1:
    case 8:
        if (press == 0) {
            return p;
        }
        next = 1;
        break;
    default:
        return p;
    }
    *state = next;
    D_8007CD2C = 0;
    D_8007CD30 = 0;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80073C78);
#endif

#include "ovl/shared/s_main_sel_8007438C.c"

#ifdef NON_MATCHING
/* What is saved at place slot (1, 2) of the card: course, boarder and his board */
void *func_8007467C(ShGsOT *ot, void *p, s16 slot) {
    static const char *const course[10] = {
        "WHITE RESORT",    "SUNSET DOWNHILL", "BEAR IN THE FOREST", "RAILROAD TRIP", "TAKE IT EASY",
        "PIPELINE CANYON", "FREEZING POINT",  "WINDING RIVER",      "SNOW RUINS",    "DIVE INTO THE CAVE"};
    static const char *const who[7] = {"YAGGI", "JIN", "CINDY", "IRIN", "BOSS", "GRAY", "SNOWMAN"};
    static const char *const style[5] = {"FREE RIDE", "ALL ROUND", "ALPINE   ", "GRAY     ", "SNOWMAN  "};
    static const char *const type[4] = {"TYPE_1 ", "TYPE_2 ", "TYPE_3 ", "SPECIAL"};
    MsGhost *g = &D_8007CD48[slot - 1];
    s32 colour = slot == 1 ? 3 : 5;
    s32 own = g->who == 5 || g->who == 6;

    if (!(D_8007CD44 & slot)) {
        return func_8005E3F0(ot, p, "No Data", 0x80, 0xB0, 1, 1);
    }
    p = func_8005E3F0(ot, p, "Course", 0x60, 0xA0, colour, 1);
    p = func_8005E3F0(ot, p, "Player", 0x60, 0xB0, colour, 1);
    p = func_8005E3F0(ot, p, "Board ", 0x60, 0xC0, colour, 1);
    p = func_8005E3F0(ot, p, (char *)course[g->course], 0x98, 0xA0, 1, 1);
    p = func_8005E3F0(ot, p, (char *)who[g->who], 0x98, 0xB0, 1, 1);
    p = func_8005E3F0(ot, p, (char *)style[own ? g->who - 2 : g->kind >> 2], 0x98, 0xC0, 1, 1);
    p = func_8005E3F0(ot, p, (char *)type[own ? 3 : g->kind & 3], 0x98, 0xD0, 1, 1);
    if (g->mirror != 0) {
        p = func_8005E3F0(ot, p, "M", 0x58, 0xA0, 4, 1);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8007467C);
#endif

#include "ovl/shared/s_main_sel_80074AE0.c"

#include "ovl/shared/s_main_sel_80074B38.c"

#include "ovl/shared/s_main_sel_80074C28.c"

#include "ovl/shared/s_main_sel_80074CC8.c"

#include "ovl/shared/s_main_sel_80074D10.c"

#include "ovl/shared/s_comb_80097074.c"

#include "ovl/shared/s_comb_8009711C.c"

#include "ovl/shared/s_comb_800971C0.c"

#include "ovl/shared/s_comb_80089504.c"

#include "ovl/shared/s_comb_800896C0.c"

#include "ovl/shared/s_comb_80089C40.c"

#include "ovl/shared/s_comb_80089EB0.c"

#include "ovl/shared/s_comb_8008A50C.c"

#include "ovl/shared/s_comb_8008AB98.c"

#include "ovl/shared/s_comb_8008AFF8.c"

#include "ovl/shared/s_comb_8008B418.c"

#include "ovl/shared/s_comb_8008B604.c"

#include "ovl/shared/s_comb_8008B68C.c"

#include "ovl/shared/s_comb_8008B9DC.c"

#include "ovl/shared/s_omt_80085F24.c"

#include "ovl/shared/s_omt_800860A0.c"

#include "ovl/shared/s_omt_800862C4.c"

#include "ovl/shared/s_main_sel_800783BC.c"

#include "ovl/shared/s_omt_80086C84.c"

#include "ovl/shared/s_main_sel_80078868.c"

#include "ovl/shared/s_hp_8008836C.c"

#include "ovl/shared/s_hp_800884D0.c"

#include "ovl/shared/s_hp_800885D8.c"

#include "ovl/shared/s_main_sel_8007926C.c"

#include "ovl/shared/s_hp_80088E54.c"

#include "ovl/shared/s_hp_80088F20.c"

#include "ovl/shared/s_main_sel_80079B9C.c"

#include "ovl/shared/s_main_sel_80079CD4.c"

#include "ovl/shared/s_main_sel_80079E38.c"
