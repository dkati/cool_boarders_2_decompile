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
extern s32 g_CoursePieces;
extern s16 g_WallCheckShiftZ2[];
extern s32 Ground_Height();
extern void Ground_NearestPoint();
extern s32 Rider_HitCourseEdge();
extern s32 WALK_HITS();
extern void WALK_REC();
extern void Rider_Bounce();
#ifdef OVL_TM
extern s16 g_ParkPart;           /* part of the course the rider is in */
extern s16 g_ParkPartModel[];         /* which course model each part uses */
extern void Walls_Set();
extern void Rider_CrossLines();
#endif
typedef struct { s32 x, y, z, w; } S8006BCA0_V;
typedef struct { s16 x, y, z, w; } S8006BCA0_SV;
typedef struct { u8 b[0x58]; } S8006BCA0_B;

#ifdef NON_MATCHING
#ifndef OVL_TM
/* Would the move from the old place to the new one cross a wall of
   triangle idx? r->0 points at that triangle while the check runs. */
static s32 Rider_CrossesWall2(u8 *r, u8 *q, u8 *nq, s32 idx, s32 gnd) {
    S8006BCA0_V a, b;
    s32 save, hit;

    if (*(s32 *)(q + 4) == *(s32 *)(nq + 4) && *(s32 *)(q + 0xC) == *(s32 *)(nq + 0xC)) {
        return 0;
    }
    save = *(s32 *)r;
    *(s32 *)r = g_CoursePieces + idx * 0x38;
    a = *(S8006BCA0_V *)(q + 4);
    a.x += g_WallCheckShiftZ2[-1];
    a.z += g_WallCheckShiftZ2[0];
    b = *(S8006BCA0_V *)(nq + 4);
    b.x += g_WallCheckShiftZ2[-1];
    b.z += g_WallCheckShiftZ2[0];
    hit = WALK_HITS(r, &a, &b, gnd);
    *(s32 *)r = save;
    return hit;
}
#endif

/* One frame of movement on the ground: add the push (RIDER_PUSH) to the speed
   (RIDER_VELOCITY), move, find the ground there, undo the move when it is off the
   course, too steep or through a wall, then work the speed out again from
   the distance really covered. `fast` > 0 lets the rider follow bigger
   drops before he counts as in the air. Returns -1 if he moved, else 0.
   Ground records (0x58 bytes): r+RIDER_KEYS new, r+RIDER_LAST old, r+0x130 special.
   TM has no walls; there the course goes on with the next part. */
s32 Rider_MoveOnGround2(u8 *r, s32 fast) {
    u8 *nq = r + RIDER_KEYS;
    u8 *q = r + RIDER_LAST;
    u8 *sq = r + 0x130;
    S8006BCA0_V push, vel, v, op, np;
    S8006BCA0_SV d, e, dir, nrm;
    s32 oldgnd, keep, state, gnd, drop, lim, flag, ok;
    s32 dot, len, l0, l1, n;
    u8 *t;

    push = *(S8006BCA0_V *)(r + RIDER_PUSH);
    vel = *(S8006BCA0_V *)(r + RIDER_VELOCITY);
    op = *(S8006BCA0_V *)(r + RIDER_LAST_POS);
    flag = 0;
    ok = 0;
    oldgnd = *(s32 *)(r + 0xCC);
    keep = *(s32 *)(r + RIDER_KEYS);
    state = *(s16 *)(r + RIDER_AIR);
    *(s32 *)(r + RIDER_PUSH) = 0;
    *(s32 *)(r + RIDER_PUSH + 0x4) = 0;
    *(s32 *)(r + RIDER_PUSH + 0x8) = 0;
    if (*(s32 *)(r + 0x98) == 0) {
        oldgnd = Ground_Height(&op, *(s16 *)(r + RIDER_LAST_PIECE), q, 0);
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
    gnd = Ground_Find(&np, *(s16 *)(r + RIDER_LAST_PIECE), nq, 0);
    if (*(s16 *)(nq + 0x14) < 0) { /* off the course */
        Rider_HitCourseEdge(r, &op, &np, *(s16 *)(r + RIDER_LAST_PIECE), 0);
        *(S8006BCA0_B *)nq = *(S8006BCA0_B *)q;
        goto end;
    }
    if (gnd < np.y) { /* below the ground: lift him onto it */
        flag = -1;
        *(s32 *)(nq + 8) += (gnd - np.y) / BY_RIDER(4, 4, 4, 2);
        Ground_NearestPoint(nq, &np);
        gnd = Ground_Find(&np, *(s16 *)(nq + 0x14), nq, 0);
        if (*(s16 *)(nq + 0x14) < 0) {
            gnd = oldgnd;
            if (gnd >= np.y) {
                gnd = np.y;
            }
            np = op;
            *(S8006BCA0_B *)nq = *(S8006BCA0_B *)q;
        }
        np.y = gnd;
        *(s32 *)(nq + 8) = gnd;
        if (gnd < op.y) { /* uphill: more than 60 degrees off the wanted way? */
            dot = dir.x * (np.x - op.x) + dir.y * (np.y - op.y) + dir.z * (np.z - op.z);
            len = SquareRoot0(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            len *= SquareRoot0((np.x - op.x) * (np.x - op.x) + (np.y - op.y) * (np.y - op.y) +
                               (np.z - op.z) * (np.z - op.z));
            if (dot < (len >> 6) * (rcos(0x2AA) >> 6)) {
                flag = -2;
                nrm.x = -*(s32 *)(q + 0x44);
                nrm.y = 0;
                nrm.z = *(s32 *)(q + 0x3C);
                Rider_Bounce(r, &dir, &nrm, 2);
                if (*(s32 *)(r + RIDER_OUTSIDE) == -1) {
                    *(s16 *)(r + RIDER_GONE) = -1;
                }
            }
        }
    }
    if (flag == -2 || Rider_CheckGround2(r, q, nq) != 0) {
        *(S8006BCA0_B *)nq = *(S8006BCA0_B *)q;
        goto end;
    }
#ifndef OVL_TM
    if (*(s32 *)(sq + 0x18) == -1) {
        gnd = *(s32 *)(sq + 0x4C);
    }
    if (Rider_CrossesWall2(r, q, nq, *(s16 *)(q + 0x14), gnd) != 0 ||
        Rider_CrossesWall2(r, q, nq, *(s16 *)(nq + 0x14), gnd) != 0) {
        *(S8006BCA0_B *)nq = *(S8006BCA0_B *)q;
        goto end;
    }
#endif

    /* on the ground (0) or in the air (2)? small drops are followed */
    t = *(s32 *)(sq + 0x18) == -1 ? sq : nq;
    drop = gnd - np.y;
    lim = fast > 0 ? 0xFA : 0x64;
    if (state == 1 || state == 2) {
        if (drop <= 0) {
            *(s16 *)(t + 0x16) = 0;
        }
    } else if (drop <= lim) {
        *(s16 *)(t + 0x16) = 0;
        if (drop > 0) {
            *(s32 *)(t + 8) = *(s32 *)(t + 0x4C) - (drop >> 1);
        }
    } else {
        *(s16 *)(t + 0x16) = 2;
    }
    np.y = *(s32 *)(t + 8);
    if (t == sq) {
        *(s16 *)(nq + 0x16) = *(s16 *)(sq + 0x16);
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
    *(s32 *)(r + RIDER_VELOCITY) = v.x;
    *(s32 *)(r + RIDER_VELOCITY + 0x4) = v.y;
    *(s32 *)(r + RIDER_SPEED) = l1;
    *(s32 *)(r + RIDER_VELOCITY + 0x8) = v.z;
    *(s32 *)(nq + 8) = np.y;
#ifdef OVL_TM
    if (*(s16 *)(q + 0x14) == 7 && *(s16 *)(nq + 0x14) == 0) { /* into the next part */
        g_ParkPart++;
        Walls_Set(g_ParkCourses[g_ParkPartModel[g_ParkPart]].head, NULL);
    }
#else
    WALK_REC(r, q + 4, nq + 4);
    if (*(s16 *)(q + 0x14) != *(s16 *)(nq + 0x14)) { /* another triangle */
        *(s32 *)r = g_CoursePieces + *(s16 *)(nq + 0x14) * 0x38;
        t = *(u8 **)r;
        *(s16 *)(r + 0x14) = *(s16 *)(t + 0xC);
        *(s16 *)(r + 0x16) = *(s16 *)(t + 0xE);
        *(s16 *)(r + 0x18) = *(s16 *)(t + 0x10);
        *(s32 *)(r + 4) = *(s32 *)t;
        *(s32 *)(r + 8) = *(s32 *)(t + 4);
        *(s32 *)(r + 0xC) = *(s32 *)(t + 8);
        WALK_REC(r, q + 4, nq + 4);
    }
#endif
end:
#ifdef OVL_TM
    Rider_CrossLines();
#endif
    *(s32 *)nq = keep;
    *(s32 *)(nq + 0x18) = -1;
    return ok;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_MoveOnGround2);
#endif
#undef WALK_HITS
#undef WALK_REC
