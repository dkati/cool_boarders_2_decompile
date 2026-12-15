extern void Hud_DrawStartSign();
extern void Hud_DrawReplaySign();
extern void Hud_DrawCheckpoint();
extern void Hud_DrawEndMenu();
extern void Hud_DrawLongTimeLeft();
extern s32 g_RaceStage; /* replay kind */

#ifdef PORT
extern char *g_PipeGrabNames[2][13], *g_PipeFlipNames[6];
extern char *strcpy(), *strcat();
extern int strlen(), sprintf();

#define TRICK_LINES 14 /* in the list, one for each trick */
#define TRICK_NAME 64

/* Write what t is for the list: FS or BS for a spin, flip and spin, a Rodeo or Cork,
   then the grabs; nothing for a fall or only a jump. The way a spin turns is the wall's
   side, the other way for an alley-oop (up the wall). Alley-oops are not named. */
static void _trick_line(ShTrick *t, char *s) {
    s32 turns = t->halfTurns < 0 ? -t->halfTurns : t->halfTurns;
    s32 side = t->backside != 0;
    s32 n;

    s[0] = 0;
    if (t->made == 0) {
        return;
    }
    if (turns >= 2) { /* half a turn is only the way back */
        strcat(s, (t->backside != 0) != (t->alleyoop != 0) ? "BS " : "FS ");
    }
    if (t->flips != 0) {
        strcat(s, g_PipeFlipNames[(t->flips < 0) + (t->halfTurns == 0 ? 0 : t->halfTurns < 0 ? 4 : 2)]);
    }
    if (turns >= 2) {
        sprintf(s + strlen(s), "%d ", turns * 180);
    }
    if (t->pad9 != 0) { /* a Rodeo or Cork (port/new_grabs.c) */
        strcat(s, port_air_name(t->pad9, t->pad12));
        strcat(s, " ");
    }
    if (t->grab1 >= 0 && t->grab1 < 13) {
        strcat(s, g_PipeGrabNames[side][t->grab1]);
    }
#ifdef PORT /* the new grabs (port/new_grabs.c) */
    else if (t->grab1 >= GAME_GRABS && t->grab1 < GAME_GRABS + PORT_GRABS) {
        strcat(s, port_grab_name(t->grab1 - GAME_GRABS));
    }
#endif
    if (t->grab2 >= 0 && t->grab2 < 13) {
        strcat(s, " to ");
        strcat(s, g_PipeGrabNames[side][t->grab2]);
    }
#ifdef PORT
    else if (t->grab2 >= GAME_GRABS && t->grab2 < GAME_GRABS + PORT_GRABS) {
        strcat(s, " to ");
        strcat(s, port_grab_name(t->grab2 - GAME_GRABS));
    }
#endif
    for (n = strlen(s); n != 0 && s[n - 1] == ' ';) {
        s[--n] = 0;
    }
}

/* A text in the letters of the trick names (8 x 12), made smaller */
static void _small_text(u32 *ot, char *s, s32 x, s32 y, s32 red, s32 green, s32 blue) {
    ShFont *c = &g_Fonts[g_BigTextFont];

    for (; *s != 0; s++, x += 5) {
        POLY_FT4 *p = (POLY_FT4 *)g_NextPrim;
        s32 u = c->u + (*s & 0xF) * 8, v = c->v + ((*s >> 4) - 2) * 12;

        if (*s == ' ') {
            continue;
        }
        setlen(p, 9);
        setcode(p, 0x2C);
        p->r0 = red;
        p->g0 = green;
        p->b0 = blue;
        p->x0 = p->x2 = x;
        p->x1 = p->x3 = x + 6;
        p->y0 = p->y1 = y;
        p->y2 = p->y3 = y + 9;
        p->u0 = p->u2 = u;
        p->u1 = p->u3 = u + 8;
        p->v0 = p->v1 = v;
        p->v2 = p->v3 = v + 12;
        p->clut = GetClut(c->clutX, c->clutY);
        p->tpage = GetTPage(0, 0, c->texX & 0xFFC0, c->texY & 0xFF00);
        addPrim(ot, p);
        g_NextPrim = (u32 *)(p + 1);
    }
}

/* The tricks of this run at the left, each once with how often he made it; the
   newest is green, as the judges give less for the same again. When there is no room
   the oldest are left out. Darker behind the pause menu. */
static void _draw_trick_list(DrawTable *w, Rider *r, s32 paused) {
    static struct {
        char name[TRICK_NAME];
        s32 times;
    } list[REC_TRACKS];
    s32 i, k, l, n = 0, newest = -1, y = -0x56;
    char text[TRICK_NAME + 8];

    for (i = 0; i < r->trickCount && i < REC_TRACKS; i++) {
        newest = -1;
        _trick_line(&r->tricks[i], list[n].name);
        if (list[n].name[0] == 0) {
            continue;
        }
        list[n].times = 0;
        for (k = 0; k < n; k++) {
            for (l = 0; list[k].name[l] == list[n].name[l] && list[k].name[l] != 0; l++) {
            }
            if (list[k].name[l] == list[n].name[l]) {
                break;
            }
        }
        if (k == n) {
            n++;
        }
        list[k].times++;
        newest = k;
    }
    for (i = n > TRICK_LINES ? n - TRICK_LINES : 0; i < n; i++, y += 9) {
        strcpy(text, list[i].name);
        if (list[i].times > 1) {
            sprintf(text + strlen(text), " x%d", list[i].times);
        }
        l = paused ? 0x38 : 0x80;
        k = i == newest ? l / 8 : l;
        _small_text(w->org + 3, text, -0x9A, y, k, l, k);
    }
}
#endif

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking replay sign */
void Hud_DrawSigns(DrawTable *w, Rider *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);

    Hud_DrawStartSign(w, &r->startSign, hold);
    Hud_DrawCheckpoint(w, 1, &r->checkpointSign, hold, 0);
    Hud_DrawEndMenu(w, &r->endSign, hold);
    if (mode != 3) {
        if (r->timeLeft >= 0) {
            Hud_DrawLongTimeLeft(w, r->timeLeft, 0, 0);
#ifdef PORT
            _draw_trick_list(w, r, hold);
#endif
        }
        return;
    }
    if (g_RaceStage >= 6 && g_RaceStage < 8) {
        Hud_DrawReplaySign(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawSigns);
#endif
