/* for: comb free hp omt sbc1 tm vs */
typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, pad9;
    s16 hA, hC, hE;
    u16 h10;
    u8 pad12[2];
    s32 w14;
    u8 pad18[0x18];
    s16 lip; /* 0x30 */
} S8006B370;
typedef struct {
    char *s[14];
} S8006B370_L;
extern S8006B370_L sd_comb_80098A58; /* the labels */
extern char sd_comb_80098A90[];      /* "%s%d"-style format */
extern s32 sd_comb_800A5D28;
extern int sprintf();
#ifdef OVL_HP
extern char D_8009229C[], D_800922A4[], D_800922AC[]; /* "Lip=%s", "LEFT", "RIGHT" */
#define LINES 14
#else
#define LINES 12
#endif
extern void s_comb_80095E90();

#ifdef NON_MATCHING
/* Debug display: lines "label value" of the settings block s */
void s_comb_8006B370(ShWidget *w, S8006B370 *s) {
    S8006B370_L lab;
    char line[16][0x20];
    s32 v[14];
    s32 i, y;

    lab = sd_comb_80098A58;
    v[0] = s->w14;
    v[1] = s->b0;
    v[2] = s->b1;
    v[3] = s->b2;
    v[4] = s->b4;
    v[5] = s->b5;
    v[6] = s->b3;
    v[7] = s->b6;
    v[8] = s->hA;
    v[9] = s->hC;
    v[10] = s->hE;
    v[11] = s->h10;
    v[12] = s->b7;
    v[13] = s->b8;
    for (i = 0; i < 14; i++) {
        sprintf(line[i], sd_comb_80098A90, lab.s[i], v[i]);
    }
    y = -0x10;
    for (i = 0; i < LINES; i++) {
        y += 8;
        s_comb_80095E90(w->unk4 + 0xC, sd_comb_800A5D28, line[i], -0x98, y, 0);
    }
#ifdef OVL_HP
    sprintf(line[0], D_8009229C, s->lip != 0 ? D_800922AC : D_800922A4);
    s_comb_80095E90(w->unk4 + 0xC, sd_comb_800A5D28, line[0], -0x98, y + 8, 0);
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006B370);
#endif
#undef LINES
