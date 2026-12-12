/* for: mode_sel tm */
#if defined(OVL_MAIN_SEL)
#define LET_V 0x80
#define LET_CLUT 0x7474
#define LET_PAGE 0x1C
#elif defined(OVL_MODE_SEL)
#define LET_V 0
#define LET_CLUT 0x73F1
#define LET_PAGE 8
#else
#define LET_V 0
#define LET_CLUT 0x73F1
#define LET_PAGE 0x17
#endif
typedef struct { TexCell c[3]; } S80088694_P;
extern S80088694_P sd_tm_800936C4;
extern void *s_tm_800888EC(u_long *ot, void *p, s32 x, s32 y, s32 t);
extern void *s_tm_80088A60(u_long *ot, void *p, s32 x, s32 y, s32 item, s32 blink);
extern void *s_tm_80088E38(u_long *ot, void *p, s32 x, s32 y, s32 a, s32 b);
extern void *func_80012950();
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* One row of the trick ranking: place, name, time, grade, tricks made and
   missed. e = {name[4], s16 grade, made, missed, s32 time at 0xC} */
void *s_tm_80088694(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel) {
    S80088694_P places = sd_tm_800936C4;
    SPRT_16 *s;
    s32 i;
    u8 c;

    p = func_80012950(ot, p, x, y + 3, &places.c[place], 0x80);
    p = func_80012B6C(ot, p, places.c[place].tpage);
    for (i = 0; i < 4; i++) {
        s = p;
        c = e[i] - 0x30;
        setlen(s, 3);
        setcode(s, 0x7C);
        s->x0 = x + 0xD9 + i * 0x10;
        s->y0 = y + 3;
        s->u0 = (c & 0xF) * 0x10;
        s->v0 = (c & 0xF0) - LET_V;
        s->clut = LET_CLUT;
        s->r0 = s->g0 = s->b0 = 0x80;
        addPrim(ot, s);
        p = s + 1;
    }
    p = func_80012B6C(ot, p, LET_PAGE);
    p = s_tm_800888EC(ot, p, x + 0x97, y + 3, *(s32 *)(e + 0xC));
    p = s_tm_80088A60(ot, p, x + 0x19, y + 3, *(u16 *)(e + 4), sel);
    return s_tm_80088E38(ot, p, x + 0x5A, y, *(u16 *)(e + 6), *(u16 *)(e + 8));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_tm_80088694);
#endif
#undef LET_V
#undef LET_CLUT
#undef LET_PAGE
