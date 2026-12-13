typedef struct {
    u8 u, v;
    u16 w, h;
    u16 clut;
    u16 tpage;
} S80085878_C;
typedef struct {
    S80085878_C c[6];
} S80085878_T;
typedef struct {
    u8 frame[4];
    u8 label[4];
} S80085878_K;
extern S80085878_T sd_omt_800933B4; /* the 6 labels */
extern S80085878_K sd_omt_800933F0; /* colours */
extern void *SixScores_DrawScore();
extern void *Draw_SpriteRgb();
extern void *Draw_TexturePage();
extern void *Draw_Panel();

#ifdef NON_MATCHING
/* Six score columns (values v[5]..v[0], right to left, each with its own
   animation delay), their labels above, and a frame around it all */
s32 SixScores_DrawColumns(u_long *ot, void *p, s32 *v, s32 x, s32 t) {
    S80085878_T lab = sd_omt_800933B4;
    S80085878_K col = sd_omt_800933F0;
    s32 i;

    for (i = 5; i >= 0; i--) {
        t += 3;
        p = SixScores_DrawScore(ot, p, x + 0x5F - (5 - i) * 0x30, -0x18, v[i], t - 0xF);
    }
    for (i = 0; i < 6; i++) {
        p = Draw_SpriteRgb(ot, p, i * 0x30 + (x - 0x89), -0x2E, &lab.c[i], col.label, 0);
        p = Draw_TexturePage(ot, p, lab.c[i].tpage);
    }
    return (s32)Draw_Panel(ot, p, x - 0x91, -0x30, 0x122, 0x22, 2, col.frame, 0x80, 0x80);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, SixScores_DrawColumns);
#endif
