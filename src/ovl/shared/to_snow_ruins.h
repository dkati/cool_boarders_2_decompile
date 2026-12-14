/* For trying out the end of the competition (only the PC program): F9 leads from any jump or race of it to
   just before the finish line of Snow Ruins, with the first place (9 points) in all stages before it. */
#define SNOW_RUINS 8         /* the stage; only the hard mode has one more */
#define TO_SNOW_RUINS 9      /* g_RaceEnd: that way out of a race; then race_entry.inc goes on */
extern s32 port_snow_ruins_key(void);    /* port/platform.c: the key was pressed */
extern s32 port_snow_ruins_trip(s32 on); /* on the way there? Returns what it was before */

static void _places_to_snow_ruins(void) {
    s32 me = g_Race->rider;
    s32 i, k, n = 0;

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 10; k++) { /* the others share the places after the first in turn */
            g_Contest->e[i].places[k] = k >= SNOW_RUINS ? -1 : i == me ? 0 : 1 + (n + k) % 7;
        }
        n += i != me;
        g_Contest->e[i].sum = i == me ? 0 : n * 2000; /* how much later he starts, in ms */
    }
    g_Contest->place = 0;
    g_Contest->round = SNOW_RUINS;
}

#ifdef OVL_SBC2
#define TO_FINISH_TIME (3 * 60 * 30) /* frames that each section left out costs: never a best time */
#define TO_FINISH_BACK 6000 /* how far before the line */
extern u8 *g_WallPoints;         /* points: s32 x, z */
extern s32 g_Mirrored;
extern s32 Rider_PutOnGround();
extern long catan();
extern void Rider_ClearState2();
extern void Camera_FollowFar2();

/* Put r on the ground at x, z, which is in or near piece `near` */
static s32 _finish_place(Rider *r, s32 near, s32 x, s32 z) {
    s32 count = *(u16 *)((u8 *)g_CoursePieces - 4);
    s32 i;

    for (i = 0; i < 40; i++) { /* it, the one before it, the one after it... */
        s32 n = i % 2 != 0 ? near - (i + 1) / 2 : near + i / 2;
        s32 dx, dz;

        if (n < 0 || n >= count) {
            continue;
        }
        dx = x - g_CoursePieces[n].pos[0];
        dz = z - g_CoursePieces[n].pos[2];
        if (dx == (s16)dx && dz == (s16)dz && Rider_PutOnGround(r, n, dx, 0, dz) != 0) {
            return 1;
        }
    }
    return 0;
}

/* A little before the finish line, at full speed towards it. The line is the last one of 0x34 (lines_crossed.h) */
static s32 _finish_go(Rider *r) {
    s32 count = *(u16 *)((u8 *)g_CoursePieces - 4);
    s32 n, i, back;

    for (n = count - 1; n >= 0; n--) {
        CoursePiece *piece = &g_CoursePieces[n];
        u16 *ids = FROM32(u16 *, piece->lines);

        for (i = 0; i < piece->lineCount; i++) {
            u16 *line = (u16 *)(g_WallLines + ids[i] * 6);
            s32 *a = (s32 *)(g_WallPoints + line[g_Mirrored != -1 ? 0 : 1] * 8);
            s32 *b = (s32 *)(g_WallPoints + line[g_Mirrored != -1 ? 1 : 0] * 8);
            s32 ang;

            if (line[2] != 0x34) {
                continue;
            }
            ang = ratan2(b[1] - a[1], a[0] - b[0]); /* against the way that crosses it */
            for (back = TO_FINISH_BACK; back > 100; back -= 200) {
                if (_finish_place(r, n, (a[0] + b[0]) / 2 + (rsin(ang) * back >> 12),
                                  (a[1] + b[1]) / 2 + (rcos(ang) * back >> 12))) {
                    s32 k = -(r->speeds.topSpeed >> 6);

                    Rider_ClearState2(r, r->switched);
                    r->velocity[0] = k * (rsin(ang) >> 6);
                    r->velocity[2] = k * (rcos(ang) >> 6);
                    r->speed = r->speeds.topSpeed;
                    r->turn.vy = (s32)((u32)(ang + (r->switched != 0 ? 0x800 : 0)) << 20) >> 20;
                    return ang;
                }
            }
        }
    }
    return -0x10000;
}

static void _to_finish(Rider *r) {
    s32 ang = _finish_go(r);
    s32 i;

    if (ang == -0x10000) {
        return; /* no such line, no ground */
    }
    r->last = r->now;
    r->last2 = r->now;
    r->gone = 0;
    r->inJump = 0;
    r->waiting = 0;
    r->start->delay = -1; /* no countdown */
    r->figure.frame = -1;
    r->figure.pose = r->switched + 7;
    Camera_SetView(r, 0);
    Camera_Clear(r->camera, (catan(0x800) * 3600) >> 12, ang, r->now.pos[0], r->now.pos[1], r->now.pos[2]);
    for (i = 0; i < 4; i++) {
        Camera_FollowFar2(r, 0, 0);
    }
    if (g_RaceClock < 0) {
        g_RaceClock = 0;
    }
    /* the sections that he has not ridden */
    for (i = r->checkpoint > 0 ? r->checkpoint : 1; i <= 3; i++) {
        g_RaceClock += TO_FINISH_TIME;
        r->record.splits[i] = g_RaceClock * 33;
    }
    g_TimeLimit = g_RaceClock * 33 + 60000;
    r->checkpoint = 3;
}
#endif

/* Each frame of a race or a jump, while it is not paused */
static void _snow_ruins_key(Rider *r, s32 key) {
#ifdef OVL_SBC2
    if (g_Contest->round == SNOW_RUINS) {
        if (port_snow_ruins_trip(0)) {
            _to_finish(r);
        } else if (key && r->checkpoint < 4) {
            _places_to_snow_ruins();
            _to_finish(r);
        }
        return;
    }
#endif
    if (key) {
        _places_to_snow_ruins();
        port_snow_ruins_trip(1);
        g_RaceEnd = TO_SNOW_RUINS;
    }
}
