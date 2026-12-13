/* for: comb free hp omt sbc1 tm vs */
typedef struct {
    char *s[14];
} TrickLabels;
extern TrickLabels g_TrickDebugLabels; /* the labels */
extern char sd_comb_80098A90[];      /* "%s%d"-style format */
extern s32 g_TextFont;
extern int sprintf();
#ifdef OVL_HP
extern char D_8009229C[], D_800922A4[], D_800922AC[]; /* "Lip=%s", "LEFT", "RIGHT" */
#define LINES 14
#else
#define LINES 12
#endif
extern void Text_Draw();

#ifdef NON_MATCHING
/* Debug display: every kind of points of jump s with its label */
void Hud_DrawTrickDebug(ShWidget *w, ShTrick *s) {
    TrickLabels lab;
    char line[16][0x20];
    s32 v[14];
    s32 i, y;

    lab = g_TrickDebugLabels;
    v[0] = s->total;
    v[1] = s->speed;
    v[2] = s->fakie;
    v[3] = s->backside;
    v[4] = s->grabs[0];
    v[5] = s->grabs[1];
    v[6] = s->hold;
    v[7] = s->landing;
    v[8] = s->spin;
    v[9] = s->flip;
    v[10] = s->both;
    v[11] = s->length;
    v[12] = s->alleyoop;
    v[13] = s->toFakie;
    for (i = 0; i < 14; i++) {
        sprintf(line[i], sd_comb_80098A90, lab.s[i], v[i]);
    }
    y = -0x10;
    for (i = 0; i < LINES; i++) {
        y += 8;
        Text_Draw(w->unk4 + 0xC, g_TextFont, line[i], -0x98, y, 0);
    }
#ifdef OVL_HP
    sprintf(line[0], D_8009229C, s->lip != 0 ? D_800922AC : D_800922A4);
    Text_Draw(w->unk4 + 0xC, g_TextFont, line[0], -0x98, y + 8, 0);
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawTrickDebug);
#endif
#undef LINES
