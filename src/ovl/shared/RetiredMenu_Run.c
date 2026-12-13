/* for: bp comb free hp vs */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S8008F078_DB;
typedef struct { s32 x, y, z; } S8008F078_P;
#ifdef OVL_HP
#define RT_ARGS void
#else
#define RT_ARGS s32 kind
typedef struct { TexCell c[4]; } S8008F078_W;
extern S8008F078_W sd_comb_80099D70;
#endif
extern TexCell sd_comb_80099D98;
extern S8008EE7C_T sd_comb_80099D50; /* the menu items */
extern s16 g_DrawBuffer;
extern s16 D_8005AB3C;
extern u16 g_FrameCount;
extern int rand();
extern int rsin(int a);
extern int rcos(int a);
extern void Screen_InitBuffers();
extern void Sound_PlayEffect();
extern void Music_Play();
extern void Music_Stop();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *MenuBackground_Draw();
extern void *Draw_TurnedCell(u32 *ot, POLY_FT4 *p, s32 x, s32 y, TexCell *t, s32 scale, s32 ang);
extern void *Records_DrawArrows(u32 *ot, void *p, s32 x, s32 y, s32 w);

#ifdef NON_MATCHING
/* The run ended early ("retired", or the other ways to end): the word drops
   in and bursts into 160 triangles, then the menu of three items can be used
   with up and down; X returns the item. kind: which word (HP has one). */
s32 RetiredMenu_Run(RT_ARGS) {
    S8008F078_DB db[2];
    u_long ot0[3], ot1[3];
    S8008F078_P pos[160]; /* z: size */
    S8008F078_P vel[160];
    struct { u8 r, g, b, on; } piece[160];
#ifdef OVL_HP
    TexCell word = sd_comb_80099D98;
    s32 off = -0x20;
#else
    S8008F078_W words = sd_comb_80099D70;
    TexCell plate = sd_comb_80099D98;
    TexCell word = words.c[kind];
    s32 off = kind == 0 ? -0x20 : 0;
#endif
    S8008F078_DB *d;
    SPRT *sp;
    POLY_F3 *t;
    S8008EE7C_T menu;
    s32 state = 0, next;
    s32 frame = 0;
    s32 sel = 0, shown = 0, result = -1;
    s32 scale = 0;
    s32 shake = 0, dy = 0, fall;
    s32 seen = 0;   /* the word is on screen */
    s32 burst = 0;  /* frames since it burst */
    s32 i, v, w, y, buf;
    s32 pad = -1, old, hit;

    Screen_InitBuffers(db, 0x8000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    for (i = 0; i < 160; i++) {
        pos[i].x = (rand() % (s16)word.w + 0x70 - (s16)word.w / 2) << 8;
        v = rand() % (s16)word.h;
        pos[i].y = (off - ((s16)word.h / 2 - 0x78) + v) << 8;
        pos[i].z = 0x300;
        vel[i].x = rand() % 0x1400 - 0xA00;
        vel[i].y = rand() % 0x1000 - 0xC00;
        vel[i].z = rand() % 16 + 4;
        piece[i].r = rand() % 96 - 0x80;
        piece[i].g = rand() % 96 + 0x20;
        piece[i].b = rand() % 96 + 0x20;
        piece[i].on = 1;
    }
    buf = (D_8005AB3C + 1) % 2;
    do {
        next = state;
        old = pad;
        pad = RacePads_Read();
        pad |= RacePads_Swap(pad);
        hit = pad ^ (old & pad);
        switch (state) {
        case 0:
            v = frame - 15;
            if (v >= 0) {
                seen = 1;
                if (v == 0) {
                    Sound_PlayEffect(0x17, 0x80);
                    shake = 10;
                }
                if (v < 30) {
                    v = frame - 30;
                    scale = 0x1000 - (v * v - 225) * 0x30;
                }
                if (frame >= 45) {
                    Sound_PlayEffect(0x18, 0x80);
                    next = 1;
                    shake = 14;
                    Music_Play(0x12, 2);
                }
            } else {
                scale = -1;
                burst = -1;
            }
            dy = 0;
            shown = -1;
            break;
        case 1:
            if (hit & 0x40) {
                Sound_PlayEffect(0x12, 0x80);
                result = sel;
            } else if ((hit & 0x1000) && sel > 0) {
                Sound_PlayEffect(0x11, 0x80);
                sel--;
            } else if ((hit & 0x4000) && sel < 2) {
                Sound_PlayEffect(0x11, 0x80);
                sel++;
            }
            dy = 0;
            scale = 0x1000;
            shown = sel;
            break;
        }
        if (shake > 0) {
            dy += frame & 1 ? shake : -shake;
            shake--;
        }
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        if (burst >= 0) {
            fall = burst * burst / 12;
            for (i = 0; i < 160; i++) {
                S8008F078_P *p = &pos[i];
                s32 s, c, a;

                if (piece[i].on == 0) {
                    continue;
                }
                a = p->x + p->y + p->z;
                s = rsin(a);
                c = rcos(a);
                t = d->cur;
                d->cur = t + 1;
                setPolyF3(t);
                t->x0 = (p->x >> 8) + (-s * -(p->z * 3) >> 21);
                t->y0 = (p->y >> 8) + (c * -(p->z * 3) >> 21) + fall;
                t->x1 = (p->x >> 8) + ((c - s) * (p->z * 2) >> 21);
                t->y1 = (p->y >> 8) + ((s + c) * (p->z * 2) >> 21) + fall;
                t->x2 = (p->x >> 8) + ((-c * 2 - s * 2) * p->z >> 21);
                t->y2 = (p->y >> 8) + ((c * 2 - s * 2) * p->z >> 21) + fall;
                setRGB0(t, piece[i].r, piece[i].g, piece[i].b);
                addPrim(d->ot + 2, t);
                p->x += vel[i].x;
                if ((u32)p->x > 0x14000) {
                    piece[i].on = 0;
                    continue;
                }
                p->y += vel[i].y;
                if ((p->y >> 8) + fall > 0xF0) {
                    piece[i].on = 0;
                } else {
                    p->z += vel[i].z;
                }
            }
        }
        if (scale > 0) {
            d->cur = Draw_TurnedCell((u32 *)(d->ot + 2), d->cur, 0x70, off + (state != 0 ? dy : 0) + 0x78, &word, scale, 0);
        }
        if (seen) {
            /* its shadow */
            sp = d->cur;
            d->cur = sp + 1;
            setSprt(sp);
            setWH(sp, word.w, word.h);
            setXY0(sp, 0x70 - (s16)word.w / 2, off - ((s16)word.h / 2 - 0x78) + dy);
            sp->u0 = word.u;
            sp->v0 = word.v;
            setRGB0(sp, 0, 0, 0);
            sp->clut = word.clut;
            addPrim(d->ot + 1, sp);
            d->cur = Draw_TexturePage(d->ot + 1, d->cur, word.tpage);
        }
#ifndef OVL_HP
        if (kind != 0) {
            d->cur = Draw_Sprite(d->ot + 2, d->cur, 0x3C, dy + 0x30, &plate, 0x80);
            d->cur = Draw_TexturePage(d->ot + 2, d->cur, plate.tpage);
        }
#endif
        menu = sd_comb_80099D50;
        v = g_FrameCount;
        y = 0x30;
        for (i = 0; i < 3; i++) {
            TexCell *c = &((TexCell *)&menu)[i];

            d->cur = Draw_Sprite(d->ot + 2, d->cur, 0xF0, y + dy, c, 0x80);
            d->cur = Draw_TexturePage(d->ot + 2, d->cur, c->tpage);
            if (i == shown) {
                w = (s16)c->w;
                d->cur = Records_DrawArrows((u32 *)(d->ot + 2), d->cur, w / 2 + 0xF0, y + (s16)c->h / 2 + dy - 8, w + 0x16 - v % 16 / 2);
            }
            y += 0x10 + (s16)c->h;
        }
        state = next;
        frame++;
        d->cur = MenuBackground_Draw(d->ot + 1, d->cur, 0, 0, 0, dy);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        burst++;
        buf = (buf + 1) % 2;
        g_FrameCount++;
    } while (result < 0);
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
    Music_Stop();
    return result;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RetiredMenu_Run);
#endif
#undef RT_ARGS
