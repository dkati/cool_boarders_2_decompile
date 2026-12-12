/* for: tm */
typedef struct { TexCell c[2]; } S8008A470_I;
typedef struct { TexCell c[6]; } S8008A470_N;
typedef struct { s32 xy[6][2]; } S8008A470_P;
typedef struct { TexCell c[11]; } S8008A470_G;
typedef struct { u8 c[4]; } S8008A470_C;
extern u16 D_80047DC0;
extern S8008A470_I D_80093790;
extern S8008A470_N D_800937A4;
extern S8008A470_P D_800937E0;
extern S8008A470_G D_80093810;
extern RECT D_80093880;
extern S8008A470_C D_80093888;
extern void *func_800130F0();
extern void *func_8008A6E0();
extern void *s_tm_800888EC(u_long *ot, void *p, s32 x, s32 y, s32 t);
extern void *s_comb_8008B9DC(u32 *ot, void *p, s32 x, s32 y, s32 w);
extern void *func_80012950();
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* TM: draw the menu after a run: six pictures, the grade, tricks made and
   missed, the time and the grade's bar (filled up to fill) on the left, two
   menu items on the right */
void *s_hp_8008A470(u_long *ot, void *p, s32 dx, s32 dy, s32 sel, s32 rank, s32 grade, s32 made, s32 missed,
                    s32 time, s32 fill) {
    S8008A470_I items = D_80093790;
    S8008A470_N pics = D_800937A4;
    S8008A470_P at = D_800937E0;
    S8008A470_G grades = D_80093810;
    RECT digits = D_80093880;
    S8008A470_C rgb = D_80093888;
    TexCell *c;
    s32 i, w, y = 0x30;

    for (i = 0; i < 6; i++) {
        p = func_80012950(ot, p, at.xy[i][0] + dx, at.xy[i][1], &pics.c[i], 0x80);
        p = func_80012B6C(ot, p, pics.c[i].tpage);
    }
    p = func_80012950(ot, p, dx + 0x4A, 0x4C, &grades.c[grade], 0x80);
    p = func_80012B6C(ot, p, grades.c[grade].tpage);
    p = func_800130F0(ot, p, &digits, 0x7376, dx + 0x58, 0x6E, made, 4, &rgb);
    p = func_800130F0(ot, p, &digits, 0x7376, dx + 0x58, 0x82, missed, 4, &rgb);
    p = s_tm_800888EC(ot, p, dx + 0x4A, 0x96, time);
    p = func_8008A6E0(ot, p, dx, fill);
    for (i = 0; i < 2; i++) {
        c = &items.c[i];
        w = (s16)c->w;
        p = func_80012950(ot, p, 0xF0, dy + y, c, 0x80);
        p = func_80012B6C(ot, p, c->tpage);
        if (i == sel) {
            p = s_comb_8008B9DC((u32 *)ot, p, w / 2 + 0xF0, y + c->h / 2 - 8, w + 0x16 - (D_80047DC0 & 0xF) / 2);
        }
        y += c->h + 0x10;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_8008A470);
#endif
