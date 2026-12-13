extern char g_SpaceText[]; /* " " */
extern void Text_Draw();
extern void Draw_AddMode();
extern s32 Trick_GetName(ShTrick *t, char *s, s32 part);
extern char *strcat();

#ifdef NON_MATCHING
/* Show the name of trick t on a see-through bar, fading in and out over
   `time` frames; on one line, or two when it is 34 letters or more. *cnt
   is the frame (nothing when < 0), counted on unless `hold`, -1 at the
   end. */
void Hud_DrawTrickName(ShWidget *w, ShTrick *t, s32 *cnt, s32 hold, s32 time) {
    char buf[2][256];
    s32 len[2];
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    ShFont *c = &g_Fonts[g_BigTextFont];
    s32 h = c->unk22;
    u8 r = c->r, g = c->g, b = c->b;
    s32 v = *cnt;
    s32 i, x, y, lines;
    DR_MODE mode;
    TILE *p;

    if (v < 0) {
        return;
    }
    if (v >= time / 2) {
        v = time - v;
    }
    v *= 10;
    if ((s16)v > 0x80) {
        v = 0x80;
    }
    if ((s16)v < 0) {
        v = 0;
    }
    Font_SetColorMode(g_BigTextFont, -1, 0x80, 0x80, 0x80);
    for (i = 0; i < 2; i++) {
        len[i] = Trick_GetName(t, buf[i], i);
    }
    lines = 2;
    if (len[0] + len[1] < 34) {
        lines = 1;
        if (len[1] != 0) {
            if (len[0] != 0) {
                strcat(buf[0], g_SpaceText);
                len[0]++;
            }
            len[0] += len[1];
            strcat(buf[0], buf[1]);
        }
    }
    for (i = 0; i < lines; i++) {
        len[i] *= 8;
        x = -len[i] / 2;
        y = i != 0 ? h + 0x48 : 0x48;
        c->r = v;
        c->g = v;
        c->b = v;
        Text_Draw(w->unk4 + 0xC, g_BigTextFont, buf[i], x, y, 0);
        p = (TILE *)g_NextPrim;
        setlen(p, 3);
        setcode(p, 0x62);
        p->x0 = x;
        p->y0 = y;
        p->r0 = p->g0 = p->b0 = v;
        p->w = len[i];
        p->h = h;
        addPrim(ot, p);
        g_NextPrim = (u32 *)(p + 1);
        SetDrawMode(&mode, 0, 0, GetTPage(0, 2, 0, 0), 0);
        Draw_AddMode(ot, &mode);
    }
    Font_SetColorMode(g_BigTextFont, 0, r, g, b);
    if (hold == 0) {
        *cnt = *cnt < time ? *cnt + 1 : -1;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawTrickName);
#endif
