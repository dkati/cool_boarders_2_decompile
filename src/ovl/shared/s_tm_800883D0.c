/* for: mode_sel tm */
typedef struct { u8 c[2][4]; } S800883D0_C;
extern S800883D0_C sd_tm_800936B0;
extern TexCell sd_tm_800936B8;
extern u8 D_80057F88[];        /* 3 entries of 0x10 bytes */
extern void *s_tm_80088694(u_long *ot, void *p, s32 x, s32 y, s32 place, u8 *e, s32 sel);
extern void *func_8001DFCC();
extern void *func_80012950();
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* The trick ranking at (x, y): three rows; row sel stands out, glow (0 to
   255) brightens its frame */
void *s_tm_800883D0(u_long *ot, void *p, s32 x, s32 y, s32 sel, s32 glow) {
    S800883D0_C cols = sd_tm_800936B0;
    TexCell title = sd_tm_800936B8;
    u8 rgb[4];
    s32 i, k;

    x += 0x14;
    y += 0x3C;
    p = func_80012950(ot, p, x, y, &title, 0x90);
    p = func_80012B6C(ot, p, title.tpage);
    p = func_8001DFCC(ot, p, x, y, (s16)title.w, title.h, 3, cols.c[0], 0x80, 0);
    y += 0x16;
    for (i = 0; i < 3; i++) {
        p = s_tm_80088694(ot, p, x, y, i, D_80057F88 + i * 0x10, i == sel);
        for (k = 0; k < 4; k++) {
            rgb[k] = cols.c[0][k];
        }
        if (i == sel) {
            for (k = 0; k < 3; k++) {
                rgb[k] += (0xFF - rgb[k]) * glow / 255;
            }
        }
        p = func_8001DFCC(ot, p, x, y, 0x118, 0x16, 3, rgb, 0x80, 0);
        y += 0x1C;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_tm_800883D0);
#endif
