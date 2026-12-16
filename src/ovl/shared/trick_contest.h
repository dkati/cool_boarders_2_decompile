/* The trick contest (only the PC program): the competition's races without the big airs, won by trick points
   (g_SetupBlock.trickContest, chosen in src/ovl/mode_sel.c). Included in Race_Loop.c of OVL_SBC2.

   The points of the race are kept in g_Contest->e[who].points, which only the big air uses: State_SetUpRace clears
   them before each stage, and save states keep them. Places are given by them in Champ_Rank (src/ovl/sbc2.c).

   Of the 8 riders only 3 are full riders at a time (the player and the two others nearest to him); the rest go on
   in a short form (Racers_Move). A full rider's jumps are scored as the game works them out (_rider_lands in
   Rider_Move.c calls _contest_scored); the computer presses the buttons of a grab in the air and lets go in time for the landing,
   or not quite, by its skill. A rider in the short form gets points, about as many as those riders make, for the
   jumping spots of his line that he passes and the places where full riders have made long jumps. */
#ifndef TRICK_CONTEST_H
#define TRICK_CONTEST_H

#define CONTEST_ON (g_SetupBlock.trickContest != 0)

static u32 g_ContestRandom = 0x2545F491;
static s32 _contest_rand(s32 n) { /* its own: the game's random numbers stay as they are */
    g_ContestRandom = g_ContestRandom * 1103515245 + 12345;
    return n > 0 ? (s32)((g_ContestRandom >> 16) % (u32)n) : 0;
}

/* The pieces of the course where a full rider has made a long jump in this race: those in the short form trick
   there too */
#define CONTEST_PIECES 512
static u8 g_ContestJumps[CONTEST_PIECES];
static s32 g_ContestFarthest, g_ContestJumpCount; /* the farthest piece a full rider has reached; long jumps seen */

static void _contest_add(s32 who, s32 points) {
    s32 n;

    if (who < 0 || who >= 8 || points <= 0) {
        return;
    }
    n = g_Contest->e[who].points + points;
    g_Contest->e[who].points = n > 0x7FFF ? 0x7FFF : n;
}

/* A full rider has landed: the game has worked out the points of the jump t (Rider_Move.c), which it counts for
   the player at the course's jumps only. Here every jump with a grab, spin or flip counts, for everybody */
static void _contest_scored(Rider *r, u8 *t, s32 fell) {
    s32 points = *(s32 *)(t + TRICK_TOTAL);
    s32 p = r->now.piece;

    if (CONTEST_ON && r->airFrames >= 12 && p >= 0 && p < CONTEST_PIECES && !g_ContestJumps[p]) {
        g_ContestJumps[p] = 1;
        g_ContestJumpCount++;
    }

    if (t[TRICK_GRABS] == 0 && *(s16 *)(t + TRICK_SPIN) == 0 && *(s16 *)(t + TRICK_FLIP) == 0) {
        return;
    }
    if (CONTEST_ON && g_RaceStage < 6 && r->start != NULL && !fell) {
        _contest_add(r->start->who, points);
    }
}

/* What a computer rider in the air is doing, by rider slot */
typedef struct {
    s32 who;            /* whose it is */
    s32 air;            /* in the air since the last frame */
    s32 d, v, a;        /* height above the course, how it changed in the last frame, and how that changed */
    s32 known;          /* frames those have been measured */
    s32 phase;          /* 0 nothing, 1 pressing the buttons of a grab, 2 holding it, 3 done */
    s32 cmd, step, up;  /* which grab, its button, released between two */
    s32 margin;         /* frames before the landing he lets go */
    s32 grabs;          /* in this jump */
} ContestAir;
static ContestAir g_ContestAir[RIDERS];

/* The skill of a rider, 0 to 3 */
static s32 _contest_skill(s32 who) {
    s32 s = g_RacerSkills[who] / 4;

    return s < 0 ? 0 : s > 3 ? 3 : s;
}

/* Frames until he lands, worked out from how his height above the course changes; 99 = not known yet */
static s32 _contest_frames_left(ContestAir *c) {
    s32 d = c->d, v = c->v, a = c->a, n;

    if (c->known < 3 || a >= 0) {
        return 99;
    }
    for (n = 0; n < 99 && d > 0; n++) {
        v += a;
        d += v;
    }
    return n;
}

/* A grab for a computer rider: one of the game's button sequences; the better ones choose longer ones */
static s32 _contest_pick(Rider *r, s32 skill) {
    s32 best = -1, i, k, tries = 1 + skill;

    for (k = 0; k < tries; k++) {
        i = _contest_rand(13);
        if (r->commands[i].count <= 0 || r->commands[i].count > 16) {
            continue;
        }
        if (best < 0 || r->commands[i].count > r->commands[best].count) {
            best = i;
        }
    }
    return best;
}

/* The buttons of computer rider r (slot k) in a trick contest: keys are those Computer_PressButtons chose */
static s32 _contest_keys(Rider *r, s32 k, s32 keys) {
    ContestAir *c = &g_ContestAir[k];
    s32 who = r->start->who;
    s32 skill = _contest_skill(who);
    s32 d, left, out = 0;
    RiderCommand *e;

    if (c->who != who) {
        memset(c, 0, sizeof(*c));
        c->who = who;
    }
    if (r->now.air == 0 || r->fall != 0) {
        c->air = 0;
        c->phase = 0;
        return keys;
    }
    d = r->now.height - r->now.pos[1]; /* up is less */
    if (d < 0) {
        d = -d;
    }
    if (!c->air) { /* he has just left the ground */
        c->air = 1;
        c->known = 0;
        c->v = c->a = 0;
        c->grabs = 0;
        c->phase = _contest_rand(100) < 55 + skill * 15 ? 1 : 3; /* not every jump */
        c->cmd = c->phase == 1 ? _contest_pick(r, skill) : -1;
        c->step = 0;
        c->up = 0;
        c->margin = 8 - skill + _contest_rand(3) - (_contest_rand(100) < 14 - skill * 4 ? 5 : 0); /* sometimes too late */
        if (c->cmd < 0) {
            c->phase = 3;
        }
    } else {
        if (c->known >= 2) {
            c->a = (c->a + (d - c->d) - c->v) / 2; /* the pull down, the course's slope with it */
        }
        c->v = d - c->d;
    }
    c->d = d;
    c->known++;
    left = _contest_frames_left(c);
    e = c->cmd >= 0 ? &r->commands[c->cmd] : NULL;
    switch (c->phase) {
    case 1: /* its buttons one after the other, each pressed anew, at once: letting go early is safe */
        if (c->known >= 5 && left < c->margin + e->count * 2) {
            c->phase = 3; /* no time for it */
            break;
        }
        if (c->up) {
            c->up = 0;
        } else if (c->step < e->count - 1) {
            out = e->keys[c->step++];
            c->up = 1;
        } else {
            out = e->keys[c->step];
            c->phase = 2;
        }
        break;
    case 2: /* held until it is time to let go (the first frames give no good guess: the push of the take-off) */
        if (c->known < 5 || left > c->margin) {
            out = e->keys[e->count - 1];
        } else {
            c->grabs++;
            c->phase = 3;
        }
        break;
    case 3: /* another one in a long jump, for the better ones */
        if (c->grabs > 0 && c->grabs <= skill && left < 99 && left > c->margin + 30) {
            c->cmd = _contest_pick(r, skill);
            if (c->cmd >= 0) {
                c->phase = 1;
                c->step = 0;
                c->up = 0;
            }
        }
        break;
    }
    return keys | out;
}

/* Riders in the short form: points for each jumping spot of their line that they pass */
static void _contest_short_form(void) {
    static s16 last[8];
    static s32 started;
    s32 full[RIDERS], i, k, who, p, skill, n;
    RiderStart *w;
    ShTrack *t;

    if (!started || g_RaceClock < 0) { /* before the start */
        for (i = 0; i < 8; i++) {
            last[i] = g_Racers[i].piece;
        }
        memset(g_ContestJumps, 0, sizeof(g_ContestJumps));
        g_ContestFarthest = 0;
        g_ContestJumpCount = 0;
        started = 1;
    }
    for (k = 0; k < RIDERS; k++) {
        full[k] = g_Riders[k]->start->who;
        if (g_ContestFarthest < g_Riders[k]->now.piece) {
            g_ContestFarthest = g_Riders[k]->now.piece;
        }
    }
    for (i = 0; i < 8; i++) {
        w = &g_Racers[i];
        who = w->who;
        p = w->piece;
        if (p == last[i]) {
            continue;
        }
        last[i] = p;
        for (k = 0; k < RIDERS && full[k] != who; k++) {
        }
        if (k < RIDERS || w->time > 0 || p < 0 || p >= w->end) {
            continue;
        }
        t = &g_Track[p];
        if (p > g_ContestFarthest) { /* where no full rider has been yet: as often as jumps came before */
            n = g_ContestFarthest >= 20 ? g_ContestJumpCount * 1000 / g_ContestFarthest : 80;
            if (_contest_rand(1000) >= n) {
                continue;
            }
        } else if (t->dx[who] == 0 && t->dz[who] == 0 && (p >= CONTEST_PIECES || !g_ContestJumps[p])) {
            continue; /* no jump here */
        }
        skill = _contest_skill(who);
        if (_contest_rand(100) >= 55 + skill * 15) {
            continue; /* no trick here */
        }
        if (_contest_rand(100) < 14 - skill * 4) {
            continue; /* he fell */
        }
        n = 100 + skill * 20 + _contest_rand(60 + skill * 20); /* about what the full ones make */
        _contest_add(who, n);
    }
}

/* Each frame of the race, not paused */
static void _contest_frame(void) {
    if (CONTEST_ON && g_RaceStage < 6) {
        _contest_short_form();
    }
}

#endif
