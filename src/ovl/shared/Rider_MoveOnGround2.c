/* for: bp hp omt sbc1 sbc2 tm */
#if OVL_RIDER == 1
#define WALK_HITS Rider_HitWalls2
#else
#define WALK_HITS Rider_HitWalls
#endif
#ifdef OVL_HP
#define WALK_REC Rider_CrossLines
#else
#define WALK_REC Rider_CrossLines2
#endif
extern s16 g_WallCheckShiftZ2[];
extern void Ground_NearestPoint();
extern s32 Rider_HitCourseEdge();
extern s32 WALK_HITS();
extern void WALK_REC();
extern void Rider_Bounce();
#if defined(PORT) && !defined(OVL_HP)
extern void port_wall_forget(void); /* port/wall_slide.c: off a wall */
extern void port_wall_step_off(s32 *pos, s32 dx, s32 dz);
#endif
#ifdef OVL_TM
extern s16 g_ParkPart;           /* part of the course the rider is in */
extern s16 g_ParkPartModel[];         /* which course model each part uses */
extern void Walls_Set();
extern void Rider_CrossLines();
#endif

#ifdef NON_MATCHING
#ifndef OVL_TM
/* Would the move from the old place to the new one cross a wall of
   triangle idx? r->piece points at that triangle while the check runs. */
static s32 Rider_CrossesWall2(Rider *r, RiderStep *q, RiderStep *nq, s32 idx, s32 gnd) {
    Vec4 a, b;
    CoursePiece *save;
    s32 hit;

    if (q->pos[0] == nq->pos[0] && q->pos[2] == nq->pos[2]) {
        return 0;
    }
    save = r->piece;
    r->piece = &g_CoursePieces[idx];
    a = *(Vec4 *)q->pos;
    a.x += AROUND(g_WallCheckShiftZ2)[-1];
    a.z += g_WallCheckShiftZ2[0];
    b = *(Vec4 *)nq->pos;
    b.x += AROUND(g_WallCheckShiftZ2)[-1];
    b.z += g_WallCheckShiftZ2[0];
    hit = WALK_HITS(r, &a, &b, gnd);
    r->piece = save;
    return hit;
}
#endif

/* One frame of movement on the ground: add the push (push) to the speed
   (velocity), move, find the ground there, undo the move when it is off the
   course, too steep or through a wall, then work the speed out again from
   the distance really covered. `fast` > 0 lets the rider follow bigger
   drops before he counts as in the air. Returns -1 if he moved, else 0.
   Ground records (0x58 bytes): now = new, last = old, slide = special.
   TM has no walls; there the course goes on with the next part. */
s32 Rider_MoveOnGround2(Rider *r, s32 fast) {
    RiderStep *nq = &r->now;
    RiderStep *q = &r->last;
    RiderStep *sq = &r->slide;
    Vec4 push, vel, v, op, np;
    SVec4 d, e, dir, nrm;
    s32 oldgnd, keep, state, gnd, drop, lim, flag, ok;
    s32 dot, len, l0, l1, n;
    RiderStep *t;

    push = *(Vec4 *)r->push;
    vel = *(Vec4 *)r->velocity;
    op = *(Vec4 *)r->last.pos;
    flag = 0;
    ok = 0;
    oldgnd = r->last.height;
    keep = r->now.keys;
    state = r->now.air;
    r->push[0] = 0;
    r->push[1] = 0;
    r->push[2] = 0;
#if defined(PORT) && !defined(OVL_HP)
    port_wall_forget();
#endif
    if (r->last.slope == 0) {
        oldgnd = Ground_Height((VECTOR *)&op, r->last.piece, q, 0);
    }
    vel.x += push.x / 30;
    vel.y += push.y / 30;
    vel.z += push.z / 30;
    d.x = (vel.x >> 4) / 30;
    d.y = (vel.y >> 4) / 30;
    d.z = (vel.z >> 4) / 30;
    d.w = 0;
    dir = d;
    np.x = op.x + d.x;
    np.y = op.y + d.y;
    np.z = op.z + d.z;
    np.w = op.w;
    gnd = Ground_Find(&np, r->last.piece, nq, 0);
    if (nq->piece < 0) { /* off the course */
        Rider_HitCourseEdge(r, &op, &np, r->last.piece, 0);
        *nq = *q;
#if defined(PORT) && !defined(OVL_HP)
        port_wall_step_off(nq->pos, d.x, d.z);
#endif
        goto end;
    }
    if (gnd < np.y) { /* below the ground: lift him onto it */
        flag = -1;
        nq->pos[1] += (gnd - np.y) / BY_RIDER(4, 4, 4, 2);
        Ground_NearestPoint(nq, &np);
        gnd = Ground_Find(&np, nq->piece, nq, 0);
        if (nq->piece < 0) {
            gnd = oldgnd;
            if (gnd >= np.y) {
                gnd = np.y;
            }
            np = op;
            *nq = *q;
        }
        np.y = gnd;
        nq->pos[1] = gnd;
        if (gnd < op.y) { /* uphill: more than 60 degrees off the wanted way? */
            dot = dir.x * (np.x - op.x) + dir.y * (np.y - op.y) + dir.z * (np.z - op.z);
            len = SquareRoot0(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            len *= SquareRoot0((np.x - op.x) * (np.x - op.x) + (np.y - op.y) * (np.y - op.y) +
                               (np.z - op.z) * (np.z - op.z));
            if (dot < (len >> 6) * (rcos(0x2AA) >> 6)) {
                flag = -2;
                nrm.x = -q->normal[2];
                nrm.y = 0;
                nrm.z = q->normal[0];
                Rider_Bounce(r, &dir, &nrm, 2);
                if (r->outside == -1) {
                    r->gone = -1;
                }
            }
        }
    }
    if (flag == -2 || Rider_CheckGround2(r, q, nq) != 0) {
        *nq = *q;
#if defined(PORT) && !defined(OVL_HP)
        port_wall_step_off(nq->pos, d.x, d.z);
#endif
        goto end;
    }
#ifndef OVL_TM
    if (sq->slope == -1) {
        gnd = sq->height;
    }
    if (Rider_CrossesWall2(r, q, nq, q->piece, gnd) != 0 ||
        Rider_CrossesWall2(r, q, nq, nq->piece, gnd) != 0) {
        *nq = *q;
#if defined(PORT) && !defined(OVL_HP)
        port_wall_step_off(nq->pos, d.x, d.z);
#endif
        goto end;
    }
#endif

    /* on the ground (0) or in the air (2)? small drops are followed */
    t = sq->slope == -1 ? sq : nq;
    drop = gnd - np.y;
    lim = fast > 0 ? 0xFA : 0x64;
    if (state == 1 || state == 2) {
        if (drop <= 0) {
            t->air = 0;
        }
    } else if (drop <= lim) {
        t->air = 0;
        if (drop > 0) {
            t->pos[1] = t->height - (drop >> 1);
        }
    } else {
        t->air = 2;
    }
    np.y = t->pos[1];
    if (t == sq) {
        nq->air = sq->air;
        if (gnd < np.y) {
            np.y = gnd;
        }
    }

    /* the speed from the real move, at the old horizontal size */
    e.x = np.x - op.x;
    e.y = np.y - op.y;
    e.z = np.z - op.z;
    v.x = e.x == d.x ? vel.x : e.x * 0x1E0;
    v.y = e.y == d.y ? vel.y : e.y * 0x1E0;
    v.z = e.z == d.z ? vel.z : e.z * 0x1E0;
    l0 = SquareRoot12((vel.x >> 6) * (vel.x >> 6) + (vel.z >> 6) * (vel.z >> 6));
    l1 = SquareRoot12((v.x >> 6) * (v.x >> 6) + (v.z >> 6) * (v.z >> 6));
    n = l1;
    if (l1 >> 6) {
        l0 >>= 6;
        n = l1 >> 6;
    }
    if (n != 0) {
        v.x = v.x * l0 / n;
        v.y = v.y * l0 / n;
        v.z = v.z * l0 / n;
    } else {
        l1 = 0;
        v.x = 0;
        v.z = 0;
    }
    ok = -1;
    r->velocity[0] = v.x;
    r->velocity[1] = v.y;
    r->speed = l1;
    r->velocity[2] = v.z;
    nq->pos[1] = np.y;
#ifdef OVL_TM
    if (q->piece == 7 && nq->piece == 0) { /* into the next part */
        g_ParkPart++;
        Walls_Set(g_ParkCourses[g_ParkPartModel[g_ParkPart]].head, NULL);
    }
#else
    WALK_REC(r, q->pos, nq->pos);
    if (q->piece != nq->piece) { /* another triangle */
        r->piece = &g_CoursePieces[nq->piece];
        r->pieceTurn[0] = r->piece->next[0];
        r->pieceTurn[1] = r->piece->next[1];
        r->pieceTurn[2] = r->piece->next[2];
        r->piecePos[0] = r->piece->pos[0];
        r->piecePos[1] = r->piece->pos[1];
        r->piecePos[2] = r->piece->pos[2];
        WALK_REC(r, q->pos, nq->pos);
    }
#endif
end:
#ifdef OVL_TM
    Rider_CrossLines();
#endif
    nq->keys = keep;
    nq->slope = -1;
    return ok;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_MoveOnGround2);
#endif
#undef WALK_HITS
#undef WALK_REC
