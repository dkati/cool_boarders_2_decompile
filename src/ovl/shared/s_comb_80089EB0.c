/* for: bp comb free main_sel mode_sel vs */
typedef struct { u8 c[2][4]; } S80089EB0_C;
typedef struct { TexCell c[2]; } S80089EB0_T;
extern S80089EB0_C sd_comb_80099A38;
extern S80089EB0_T sd_comb_80099A40;
extern u8 D_80057664[];        /* records: 0xC0 bytes per course */
extern u16 D_80047DC0;
extern void *s_comb_8008AFF8(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *func_80012950();
extern void *func_80012B6C();
extern void *func_8001DFCC();
extern char sd_comb_80099A54[]; /* "?1": which section */
extern void *s_comb_8008B418(u_long *ot, SPRT *p, s32 x, s32 y, s32 t, s32 flash);
extern void *s_comb_8008B604(u_long *ot, void *pk, s32 x, s32 y, char *text);

#ifdef NON_MATCHING
/* The best times of a course at (x, y): three rows, then the best time of each
   of the three sections in one line.
   open (0 to 0x100) unrolls the table; news (may be 0) says which lines are
   new records: they and the title flash, glow (0 to 255) brightens the frame
   of the new row. */
void *s_comb_80089EB0(u_long *ot, void *p, s32 course, s32 x, s32 y, s32 open, s32 *news, s32 glow) {
    S80089EB0_C cols = sd_comb_80099A38;
    S80089EB0_T t = sd_comb_80099A40;
    u8 *rec = D_80057664 + course * 0xC0;
    u8 rgb[4];
    s32 left = 0x5C * open / 256;
    s32 phase = 0x20 - (D_80047DC0 & 0x1F);
    s32 i, k, hot;

    y += 0x3C;
    p = func_80012950(ot, p, x + 0x18, y, &t.c[0], 0x80);
    p = func_80012B6C(ot, p, t.c[0].tpage);
    for (k = 0; k < 4; k++) {
        rgb[k] = cols.c[0][k];
    }
    if (news != 0 && (news[3] >= 0 || news[6] != 0 || news[7] != 0 || news[8] != 0)) {
        for (k = 0; k < 3; k++) {
            rgb[k] += (0xC8 - rgb[k]) * phase / 32;
        }
    }
    p = func_8001DFCC(ot, p, x + 0x18, y, (s16)t.c[0].w, t.c[0].h, 3, rgb, 0x80, 0);
    y += 0x16;
    for (i = 0; i < 3; i++) {
        u8 *e = rec + 0xC + i * 12;

        hot = news != 0 && i == news[3];
        p = s_comb_8008AFF8(ot, p, x + 0x18, y, i, e, hot);
        p = s_comb_8008B418(ot, p, x + 0x34, y, *(s32 *)e, hot);
        for (k = 0; k < 4; k++) {
            rgb[k] = cols.c[0][k];
        }
        if (hot) {
            for (k = 0; k < 3; k++) {
                rgb[k] += (0xFF - rgb[k]) * glow / 255;
            }
        }
        p = func_8001DFCC(ot, p, x + 0x18, y, 0x110, 0x10, 3, rgb, 0x80, 0);
        if (left == 0) {
            return p;
        }
        k = left < 0x16 ? left : 0x16;
        y += k;
        left -= k;
    }
    k = left < 4 ? left : 4;
    y += k;
    left -= k;
    p = func_80012950(ot, p, x + 0x18, y, &t.c[1], 0x80);
    p = func_80012B6C(ot, p, t.c[1].tpage);
    p = func_8001DFCC(ot, p, x + 0x18, y, (s16)t.c[1].w, t.c[1].h, 3, cols.c[1], 0x80, 0);
    y += left < 0x16 ? left : 0x16;
    for (i = 0; i < 3; i++) {
        sd_comb_80099A54[1] = '1' + i;
        p = s_comb_8008B604(ot, p, x + 0x18 + i * 0x5E, y, sd_comb_80099A54);
        p = s_comb_8008B418(ot, p, x + 0x2C + i * 0x5E, y, ((s32 *)rec)[i], news != 0 && news[6 + i] != 0);
    }
    p = func_8001DFCC(ot, p, x + 0x18, y, 0x110, 0x10, 3, cols.c[1], 0x80, 0);
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80089EB0);
#endif
