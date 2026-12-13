/* for: comb free hp omt sbc1 tm vs */
typedef struct {
    char *s[14];
} TrickLabels;
extern TrickLabels g_TrickDebugLabels; /* the labels */
extern char g_TrickDebugFormat[];      /* "%s%d" or like it */
extern s32 g_TextFont;
extern int sprintf();
#ifdef OVL_HP
extern char g_LipFormat[], g_LeftText[], g_RightText[]; /* "Lip=%s", "LEFT", "RIGHT" */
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
        sprintf(line[i], g_TrickDebugFormat, lab.s[i], v[i]);
    }
    y = -0x10;
    for (i = 0; i < LINES; i++) {
        y += 8;
        Text_Draw(w->unk4 + 0xC, g_TextFont, line[i], -0x98, y, 0);
    }
#ifdef OVL_HP
    sprintf(line[0], g_LipFormat, s->lip != 0 ? g_RightText : g_LeftText);
    Text_Draw(w->unk4 + 0xC, g_TextFont, line[0], -0x98, y + 8, 0);
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawTrickDebug);
#endif
#undef LINES
