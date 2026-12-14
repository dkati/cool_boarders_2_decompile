/* For trying things out (only the PC program): a key puts the first rider a little before the
   finish line. It is kept among the buttons of the run as four directions at once with
   SELECT, so that a replay, a ghost and a saved state have it too. */
#define TO_FINISH_KEYS 0xF100
#define TO_FINISH_TIME (3 * 60 * 30) /* frames that each section left out costs: never a best time */
extern s32 port_to_finish(void); /* port/platform.c: the key was pressed */
extern u8 *g_WallPoints;         /* points: s32 x, z */
extern s32 g_Mirrored;
extern s32 Rider_PutOnGround();
extern long catan();
#if defined(OVL_FREE) || defined(OVL_COMB) || defined(OVL_VS)
#define TO_FINISH_CLEAR Rider_ClearState
#define TO_FINISH_FOLLOW Camera_FollowFar
#else
#define TO_FINISH_CLEAR Rider_ClearState2
#define TO_FINISH_FOLLOW Camera_FollowFar2
#endif
extern void TO_FINISH_CLEAR();
extern void TO_FINISH_FOLLOW();

#define TO_FINISH_BACK 6000 /* how far before the line */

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

                    TO_FINISH_CLEAR(r, r->switched);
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
    s32 keys = r->now.keys;
    s32 ang = _finish_go(r);
    s32 i;

    if (ang == -0x10000) {
        return; /* no such line, no ground */
    }
    r->now.keys = keys;
    r->last = r->now;
    r->last2 = r->now;
    r->gone = 0;
    r->figure.frame = -1;
    r->figure.pose = r->switched + 7;
    if (r->inJump != 0) { /* as when he is put back on the course */
        r->inJump = 0;
        if (r->trickCount < r->trickMax && r->tricks != NULL) {
            *(s32 *)((u8 *)r->tricks + r->trickCount * TRICK_SIZE + 0x28) = r->jump.fromX;
            *(s32 *)((u8 *)r->tricks + r->trickCount * TRICK_SIZE + 0x2C) = r->jump.fromZ;
            r->trickCount++;
        }
    }
    Camera_Clear(r->camera, (catan(0x800) * 3600) >> 12, ang, r->now.pos[0], r->now.pos[1], r->now.pos[2]);
    for (i = 0; i < 4; i++) {
        TO_FINISH_FOLLOW(r, 0, 0);
    }
    /* the sections that he has not ridden */
    for (i = r->checkpoint > 0 ? r->checkpoint : 1; i <= 3; i++) {
        if (g_RaceClock >= 0) {
            g_RaceClock += TO_FINISH_TIME;
            r->record.splits[i] = g_RaceClock * 33;
        }
    }
    if (g_RaceClock >= 0) {
        g_TimeLimit = g_RaceClock * 33 + 60000;
    }
    r->checkpoint = 3;
}

/* Is it a moment for that? */
static s32 _may_finish(Rider *r) {
    return g_RaceStage == 2 && r->checkpoint > 0 && r->checkpoint < 4 && r->camera->view != 3 && r->camera->view != 4
#ifdef OVL_SBC2
           && r->start->delay < 0 && g_RaceClock >= 0
#endif
        ;
}
