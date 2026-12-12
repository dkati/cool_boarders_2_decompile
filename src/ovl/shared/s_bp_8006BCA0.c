/* for: bp hp omt sbc1 sbc2 tm */
#if OVL_RIDER == 1
#define WALK_HITS s_bp_8006F5A8
#else
#define WALK_HITS s_comb_80070E10
#endif
#ifdef OVL_HP
#define WALK_REC s_comb_80071348
#else
#define WALK_REC s_bp_8006FB10
#endif
extern s32 sd_comb_800A5AE8;
extern s16 sd_bp_80097D86[];
extern s32 s_comb_8006E230();
extern void s_comb_8006FC8C();
extern s32 s_comb_8006F13C();
extern s32 WALK_HITS();
extern void WALK_REC();
extern void s_comb_800728EC();
#ifdef OVL_TM
extern s16 D_8009600C;           /* part of the course the rider is in */
extern s16 D_80096010[];         /* which course model each part uses */
extern void s_comb_80070C78();
extern void s_comb_80071348();
#endif
typedef struct { s32 x, y, z, w; } S8006BCA0_V;
typedef struct { s16 x, y, z, w; } S8006BCA0_SV;
typedef struct { u8 b[0x58]; } S8006BCA0_B;

#ifdef NON_MATCHING
#ifndef OVL_TM
/* Would the move from the old place to the new one cross a wall of
   triangle idx? r->0 points at that triangle while the check runs. */
static s32 s_bp_8006BCA0_wall(u8 *r, u8 *q, u8 *nq, s32 idx, s32 gnd) {
    S8006BCA0_V a, b;
    s32 save, hit;

    if (*(s32 *)(q + 4) == *(s32 *)(nq + 4) && *(s32 *)(q + 0xC) == *(s32 *)(nq + 0xC)) {
        return 0;
    }
    save = *(s32 *)r;
    *(s32 *)r = sd_comb_800A5AE8 + idx * 0x38;
    a = *(S8006BCA0_V *)(q + 4);
    a.x += sd_bp_80097D86[-1];
    a.z += sd_bp_80097D86[0];
    b = *(S8006BCA0_V *)(nq + 4);
    b.x += sd_bp_80097D86[-1];
    b.z += sd_bp_80097D86[0];
    hit = WALK_HITS(r, &a, &b, gnd);
    *(s32 *)r = save;
    return hit;
}
#endif

/* One frame of movement on the ground: add the push (0x48D0) to the speed
   (0x48E0), move, find the ground there, undo the move when it is off the
   course, too steep or through a wall, then work the speed out again from
   the distance really covered. `fast` > 0 lets the rider follow bigger
   drops before he counts as in the air. Returns -1 if he moved, else 0.
   Ground records (0x58 bytes): r+0x28 new, r+0x80 old, r+0x130 special.
   TM has no walls; there the course goes on with the next part. */
s32 s_bp_8006BCA0(u8 *r, s32 fast) {
    u8 *nq = r + 0x28;
    u8 *q = r + 0x80;
    u8 *sq = r + 0x130;
    S8006BCA0_V push, vel, v, op, np;
    S8006BCA0_SV d, e, dir, nrm;
    s32 oldgnd, keep, state, gnd, drop, lim, flag, ok;
    s32 dot, len, l0, l1, n;
    u8 *t;

    push = *(S8006BCA0_V *)(r + RO(0x48D8));
    vel = *(S8006BCA0_V *)(r + RO(0x48E8));
    op = *(S8006BCA0_V *)(r + 0x84);
    flag = 0;
    ok = 0;
    oldgnd = *(s32 *)(r + 0xCC);
    keep = *(s32 *)(r + 0x28);
    state = *(s16 *)(r + 0x3E);
    *(s32 *)(r + RO(0x48D8)) = 0;
    *(s32 *)(r + RO(0x48DC)) = 0;
    *(s32 *)(r + RO(0x48E0)) = 0;
    if (*(s32 *)(r + 0x98) == 0) {
        oldgnd = s_comb_8006E230(&op, *(s16 *)(r + 0x94), q, 0);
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
    gnd = s_comb_8006FB98(&np, *(s16 *)(r + 0x94), nq, 0);
    if (*(s16 *)(nq + 0x14) < 0) { /* off the course */
        s_comb_8006F13C(r, &op, &np, *(s16 *)(r + 0x94), 0);
        *(S8006BCA0_B *)nq = *(S8006BCA0_B *)q;
        goto end;
    }
    if (gnd < np.y) { /* below the ground: lift him onto it */
        flag = -1;
        *(s32 *)(nq + 8) += (gnd - np.y) / BY_RIDER(4, 4, 4, 2);
        s_comb_8006FC8C(nq, &np);
        gnd = s_comb_8006FB98(&np, *(s16 *)(nq + 0x14), nq, 0);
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
                s_comb_800728EC(r, &dir, &nrm, 2);
                if (*(s32 *)(r + RO(0x48B8)) == -1) {
                    *(s16 *)(r + RO(0x48C0)) = -1;
                }
            }
        }
    }
    if (flag == -2 || s_bp_8006ECA4(r, q, nq) != 0) {
        *(S8006BCA0_B *)nq = *(S8006BCA0_B *)q;
        goto end;
    }
#ifndef OVL_TM
    if (*(s32 *)(sq + 0x18) == -1) {
        gnd = *(s32 *)(sq + 0x4C);
    }
    if (s_bp_8006BCA0_wall(r, q, nq, *(s16 *)(q + 0x14), gnd) != 0 ||
        s_bp_8006BCA0_wall(r, q, nq, *(s16 *)(nq + 0x14), gnd) != 0) {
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
    *(s32 *)(r + RO(0x48E8)) = v.x;
    *(s32 *)(r + RO(0x48EC)) = v.y;
    *(s32 *)(r + RO(0x48F8)) = l1;
    *(s32 *)(r + RO(0x48F0)) = v.z;
    *(s32 *)(nq + 8) = np.y;
#ifdef OVL_TM
    if (*(s16 *)(q + 0x14) == 7 && *(s16 *)(nq + 0x14) == 0) { /* into the next part */
        D_8009600C++;
        s_comb_80070C78(D_8009DD18[D_80096010[D_8009600C]].head, NULL);
    }
#else
    WALK_REC(r, q + 4, nq + 4);
    if (*(s16 *)(q + 0x14) != *(s16 *)(nq + 0x14)) { /* another triangle */
        *(s32 *)r = sd_comb_800A5AE8 + *(s16 *)(nq + 0x14) * 0x38;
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
    s_comb_80071348();
#endif
    *(s32 *)nq = keep;
    *(s32 *)(nq + 0x18) = -1;
    return ok;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8006BCA0);
#endif
#undef WALK_HITS
#undef WALK_REC
