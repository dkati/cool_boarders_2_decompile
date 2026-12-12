/* for: hp omt */
typedef struct { TexCell c[3]; } S8008A470_I;
typedef struct { s32 xy[3][2]; } S8008A470_P;
extern u16 D_80047DC0;
extern S8008A470_I sd_hp_80093204;
extern S8008A470_I sd_hp_80093224;
extern S8008A470_P sd_hp_80093244;
#ifdef OVL_HP
#define RUN_POINTS s_hp_80088F20
#else
#define RUN_POINTS s_comb_8008B68C
#endif
extern void *RUN_POINTS(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);
extern void *s_comb_8008B9DC(u32 *ot, void *p, s32 x, s32 y, s32 w);
extern void *func_80012950();
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* Draw the menu after a run: three pictures and the run's points on the
   left, moved by dx, and the menu items on the right, moved by dy, with the
   pointer at item sel (-1: none). The points glow for a first place. */
void *s_hp_8008A470(u_long *ot, void *p, s32 dx, s32 dy, s32 sel, s32 rank, s32 v, u8 *name0, u8 *name1) {
    S8008A470_I items = sd_hp_80093204;
    S8008A470_I pics = sd_hp_80093224;
    S8008A470_P at = sd_hp_80093244;
    TexCell *c;
    s32 i, w, y = 0x30;

    for (i = 0; i < 3; i++) {
        p = func_80012950(ot, p, at.xy[i][0] + dx, at.xy[i][1], &pics.c[i], 0x80);
        p = func_80012B6C(ot, p, pics.c[i].tpage);
    }
    p = RUN_POINTS(ot, p, dx + 0x90, 0x80, v, rank == 0, 0);
    for (i = 0; i < 3; i++) {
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
#undef RUN_POINTS
