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
extern void Text_Draw();

#define TRICK_LINES 14  /* lines of the list */
#define TRICK_LETTERS 14 /* in one of them, before the "x2" */

/* Write what t is for the list into up to 3 lines: flip and spin, then the grabs, as
   many in a line as fit. Returns the number of lines: 0 for a fall or only a jump.
   The sides and alley-oops are not named: the judges do not look at them when they
   compare a jump with the one before. */
static s32 _trick_lines(ShTrick *t, char line[3][32]) {
    char part[3][32];
    s32 turns = t->halfTurns < 0 ? -t->halfTurns : t->halfTurns;
    s32 side = t->backside != 0;
    s32 i, n = 0;

    if (t->made == 0) {
        return 0;
    }
    part[0][0] = part[1][0] = part[2][0] = 0;
    if (t->flips != 0) {
        strcpy(part[0], g_PipeFlipNames[(t->flips < 0) + (t->halfTurns == 0 ? 0 : t->halfTurns < 0 ? 4 : 2)]);
        for (i = strlen(part[0]); i > 0 && part[0][i - 1] == ' ';) {
            part[0][--i] = 0;
        }
    }
    if (turns >= 2) { /* half a turn is only the way back */
        sprintf(part[0] + strlen(part[0]), t->flips != 0 ? " %d" : "%d", turns * 180);
    }
    if (t->grab1 >= 0 && t->grab1 < 13) {
        strcpy(part[1], g_PipeGrabNames[side][t->grab1]);
    }
    if (t->grab2 >= 0 && t->grab2 < 13) {
        strcpy(part[2], "+");
        strcat(part[2], g_PipeGrabNames[side][t->grab2]);
    }
    for (i = 0; i < 3; i++) {
        if (part[i][0] == 0) {
            continue;
        }
        if (n > 0 && strlen(line[n - 1]) + 1 + strlen(part[i]) <= TRICK_LETTERS) {
            strcat(line[n - 1], " ");
            strcat(line[n - 1], part[i]);
        } else {
            strcpy(line[n++], part[i]);
        }
    }
    return n;
}

static s32 _same_trick(char a[3][32], s32 na, char b[3][32], s32 nb) {
    s32 i, k;

    if (na != nb) {
        return 0;
    }
    for (i = 0; i < na; i++) {
        for (k = 0; a[i][k] == b[i][k] && a[i][k] != 0; k++) {
        }
        if (a[i][k] != b[i][k]) {
            return 0;
        }
    }
    return 1;
}

/* The tricks of this run at the left, each once with how often he made it; the
   newest is green, as the judges give less for the same again. When there is no room
   the oldest are left out. */
static void _draw_trick_list(DrawTable *w, Rider *r) {
    static struct {
        char line[3][32];
        s32 lines, times;
    } list[REC_TRACKS];
    ShFont *c = &g_Fonts[g_TextFont];
    u8 red = c->r, green = c->g, blue = c->b;
    s32 i, k, n = 0, newest = -1, lines = 0, first = 0, y = -0x56;
    char text[40];

    for (i = 0; i < r->trickCount && i < REC_TRACKS; i++) {
        s32 count = _trick_lines(&r->tricks[i], list[n].line);

        newest = -1;
        if (count == 0) {
            continue;
        }
        for (k = 0; k < n && !_same_trick(list[k].line, list[k].lines, list[n].line, count); k++) {
        }
        if (k == n) {
            list[n].lines = count;
            list[n].times = 0;
            lines += count;
            n++;
        }
        list[k].times++;
        newest = k;
    }
    while (lines > TRICK_LINES && first < n - 1) {
        lines -= list[first++].lines;
    }
    for (i = first; i < n; i++) {
        c->r = c->b = i == newest ? 0x20 : 0x80;
        c->g = 0x80;
        for (k = 0; k < list[i].lines; k++, y += 9) {
            strcpy(text, list[i].line[k]);
            if (k == list[i].lines - 1 && list[i].times > 1) {
                sprintf(text + strlen(text), " x%d", list[i].times);
            }
            Text_Draw(w->org + 3, g_TextFont, text, k == 0 ? -0x98 : -0x90, y, 0);
        }
    }
    c->r = red;
    c->g = green;
    c->b = blue;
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
            _draw_trick_list(w, r);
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
