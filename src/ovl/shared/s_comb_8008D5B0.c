/* for: bp comb free vs */
typedef struct { TexCell c[9]; } S8008D5B0_T;
typedef struct { s32 xy[5][2]; } S8008D5B0_P;
extern u16 D_80047DC0;
extern S8008D5B0_T sd_comb_80099BBC;
extern S8008D5B0_P sd_comb_80099C18;
extern void *s_comb_8008B418(u_long *ot, SPRT *p, s32 x, s32 y, s32 t, s32 flash);
extern void *s_comb_8008B9DC(u32 *ot, void *p, s32 x, s32 y, s32 w);
extern void *func_80012950();
extern void *func_80012B6C();
extern void *s_comb_8008B68C(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);

#ifdef NON_MATCHING
/* Draw the menu after a race: pictures and the run's time and two results on
   the left, moved by dx, the items on the right, moved by dy, with the pointer
   at item sel (-1: none). run = {time, points, third result, their places};
   first places glow. Item 1 only appears when full. */
void *s_comb_8008D5B0(u_long *ot, void *p, s32 dx, s32 dy, s32 sel, s32 *run, s32 full) {
    S8008D5B0_T t = sd_comb_80099BBC;      /* four items, five pictures */
    S8008D5B0_P at = sd_comb_80099C18;
    TexCell *c;
    s32 i, w, y = 0x30;

    for (i = 0; i < 5; i++) {
        p = func_80012950(ot, p, at.xy[i][0] + dx, at.xy[i][1], &t.c[4 + i], 0x80);
        p = func_80012B6C(ot, p, t.c[5].tpage);
    }
    p = s_comb_8008B418(ot, p, dx + 0x80, 0x60, run[0], run[3] == 0);
    p = s_comb_8008B68C(ot, p, dx + 0x88, 0x80, run[1], run[4] == 0, 2);
    p = s_comb_8008B68C(ot, p, dx + 0x88, 0xA0, run[2], run[5] == 0, 1);
    for (i = 0; i < 4; i++) {
        if (i == 1 && full == 0) {
            continue;
        }
        c = &t.c[i];
        p = func_80012950(ot, p, 0xF0, dy + y, c, 0x80);
        p = func_80012B6C(ot, p, c->tpage);
        if (i == sel) {
            w = (s16)c->w;
            p = s_comb_8008B9DC((u32 *)ot, p, w / 2 + 0xF0, y + c->h / 2 - 8, w + 0x16 - (D_80047DC0 & 0xF) / 2);
        }
        y += c->h + 0x10;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8008D5B0);
#endif
