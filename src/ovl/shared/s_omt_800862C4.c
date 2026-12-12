/* for: main_sel mode_sel omt */
typedef struct { u8 c[2][4]; } S800862C4_C;
typedef struct { TexCell c[2]; } S800862C4_T;
#ifdef OVL_OMT
#define RANK_ROW s_comb_8008AFF8
#define RANK_PTS s_comb_8008B68C
#else
#define RANK_ROW s_main_sel_800783BC
#define RANK_PTS s_main_sel_80078868
#endif
extern S800862C4_C sd_omt_8009344C;
extern S800862C4_T sd_omt_80093454;
extern u8 D_80057DE4[];        /* 0x68 bytes per course: three entries, two name lines */
extern void *RANK_ROW(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *RANK_PTS(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);
extern void *s_omt_80086C84(u_long *ot, void *pk, s32 x, s32 y, char *text);
extern void *func_8001DFCC();
extern void *func_80012950();
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* The ranking of one course at (x, y): the best run with the two lines of its
   trick's name, then the second and third. Row sel stands out, glow (0 to 255)
   brightens its frame. */
void *s_omt_800862C4(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 sel, s32 glow) {
    S800862C4_C cols = sd_omt_8009344C;
    S800862C4_T t = sd_omt_80093454;
    u8 *e = D_80057DE4 + course * 0x68;
    u8 rgb[4];
    s32 i, j, k, yy;

    yy = y + 0x3C;
    p = func_80012950(ot, p, x + 0x18, yy, &t.c[0], 0x80);
    p = func_80012B6C(ot, p, t.c[0].tpage);
    p = func_80012950(ot, p, (s16)t.c[0].w + x + 0x18, yy, &t.c[1], 0x80);
    p = func_80012B6C(ot, p, t.c[1].tpage);
    p = func_8001DFCC(ot, p, x + 0x18, yy, (s16)t.c[0].w + (s16)t.c[1].w, t.c[0].h, 3, cols.c[0], 0x80, 0);
    yy = y + 0x52;
    for (i = 0; i < 3; i++) {
        p = RANK_ROW(ot, p, x + 0x18, yy, i, e + i * 12, sel == 0);
        p = RANK_PTS(ot, p, x + 0x3C, yy, *(s32 *)(e + i * 12), sel == i, 0);
        for (k = 0; k < 4; k++) {
            rgb[k] = cols.c[0][k];
        }
        if (sel == i) {
            for (k = 0; k < 3; k++) {
                rgb[k] += (0xFF - rgb[k]) * glow / 255;
            }
        }
        p = func_8001DFCC(ot, p, x + 0x18, yy, 0x110, 0x10, 3, rgb, 0x80, 0);
        yy += 0x16;
        if (i == 0) {
            for (j = 0; j < 2; j++) {
                p = s_omt_80086C84(ot, p, x + 0x18, yy, (char *)e + 0x24 + j * 0x22);
                p = func_8001DFCC(ot, p, x + 0x18, yy, 0x110, 0x10, 3, cols.c[1], 0x80, 0);
                yy += 0x16;
            }
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_omt_800862C4);
#endif
#undef RANK_ROW
#undef RANK_PTS
