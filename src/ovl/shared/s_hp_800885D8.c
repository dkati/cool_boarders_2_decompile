/* for: hp main_sel mode_sel */
typedef struct { u8 c[2][4]; } S800885D8_C;
typedef struct { TexCell c[2]; } S800885D8_T;
#ifdef OVL_HP
#define RANK_ROW s_comb_8008AFF8
#else
#define RANK_ROW s_main_sel_8007926C
#endif
extern S800885D8_C sd_hp_800930D4;
extern S800885D8_T sd_hp_800930DC;
extern u8 D_80057F1C[];        /* the ranking, best trick and its name */
extern void *RANK_ROW(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *s_hp_80088E54(u_long *ot, void *p, s32 x, s32 y, u8 *text);
extern void *s_hp_80088F20(u_long *ot, void *p, s32 x, s32 y, s32 v, s32 hot, s32 blue);
extern void *func_8001DFCC();
extern void *func_80012950();
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* The half-pipe ranking at (x, y): three rows with points, then the name of
   the best trick in one or two lines. Row sel stands out, glow (0 to 255)
   brightens its frame. */
void *s_hp_800885D8(u_long *ot, void *p, s32 x, s32 y, s32 sel, s32 glow) {
    S800885D8_C cols = sd_hp_800930D4;
    S800885D8_T t = sd_hp_800930DC;
    u8 *e = D_80057F1C;
    u8 *name = D_80057F1C + 0x28;
    s32 two = name[0x22] != 0;
    u8 rgb[4];
    s32 i, k;

    x += 0x18;
    y += 0x3C;
    p = func_80012950(ot, p, x, y, &t.c[0], 0x80);
    p = func_80012B6C(ot, p, t.c[0].tpage);
    p = func_8001DFCC(ot, p, x, y, (s16)t.c[0].w, t.c[0].h, 3, cols.c[0], 0x80, 0);
    y += 0x16;
    for (i = 0; i < 3; i++) {
        p = RANK_ROW(ot, p, x, y, i, e + i * 12, i == sel);
        p = s_hp_80088F20(ot, p, x + 0x24, y, *(s32 *)(e + i * 12), i == sel, 0);
        for (k = 0; k < 4; k++) {
            rgb[k] = cols.c[0][k];
        }
        if (i == sel) {
            for (k = 0; k < 3; k++) {
                rgb[k] += (0xFF - rgb[k]) * glow / 255;
            }
        }
        p = func_8001DFCC(ot, p, x, y, 0x110, 0x10, 3, rgb, 0x80, 0);
        y += 0x16;
    }
    y += 4;
    p = func_80012950(ot, p, x, y, &t.c[1], 0x80);
    p = func_80012B6C(ot, p, t.c[1].tpage);
    p = func_8001DFCC(ot, p, x, y, (s16)t.c[1].w, t.c[1].h, 3, cols.c[1], 0x80, 0);
    for (i = 0; i < two + 1; i++) {
        y += 0x16;
        p = s_hp_80088E54(ot, p, x, y, name + i * 0x22);
        p = func_8001DFCC(ot, p, x, y, 0x110, 0x10, 3, cols.c[1], 0x80, 0);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_800885D8);
#endif
#undef RANK_ROW
