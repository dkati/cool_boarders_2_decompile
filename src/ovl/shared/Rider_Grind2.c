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
extern u8 *g_CoursePieces;
extern s32 Rail_FindPart();
extern s32 Rider_MoveOnGround2();
extern s32 Ground_Find();
extern s32 Rail_PointBeside();
extern s32 Rail_Slide();
extern s32 WALK_HITS();
extern void WALK_REC();
extern void Walls_ClearSeenPosts();
typedef struct { u8 b[0x58]; } S8006B29C_B;

#ifdef NON_MATCHING
/* Rider_Grind for the other rider layouts.
   Rail grinding (state at RIDER_RAIL: 0 off, 1/2 grinding, 3 turning on the
   rail). Off a rail, on the ground and on a course section a rail covers,
   find the rail point the rider is at; when the rail runs within 0x156 of
   the travel direction, either lock on at once (rider sideways to the
   rail) or, facing along it, when a grind button (RIDER_RAIL_POSE / RIDER_TURNING) is
   pressed. On a rail the rider is carried along it at the same speed,
   steered (state 3) with left/right, the height follows the rail and the
   next point is taken at each point; at the end or when the height is
   lost the grind ends. Otherwise the normal ground step runs. */
void Rider_Grind2(Rider *r) {
    s32 speed = r->speed;
    s32 st = r->rail;
    u32 air = (u32)r->fall;
    s16 dive = r->wobble;
    s32 head = ratan2(r->velocity[0], r->velocity[2]);
    u32 pad = (u32)r->now.keys;
    u32 old = (u32)r->last.keys;
    u8 *a = &r->now;
    u8 *b = &r->slide;
    u8 *prev = &r->last;
    s32 *p0 = NULL, *p1 = NULL;
    s32 *rail;
    s32 ang = 0, side = 0, d, e, i, k, sec, h, s;
    u32 hit;

    Walls_ClearSeenPosts();
    *(u16 *)&r->hit = 0;
    if (st == 0) {
        if (r->last.unk50 != -2 || r->last.air != 0 || air != 0 || dive != 0 ||
            g_RailCount <= 0) {
            goto off;
        }
        sec = r->last.piece;
        for (i = 0; i < g_RailCount; i++) {
            rail = (s32 *)g_Rails[i];
            if (sec < rail[0] || rail[g_RailLengths[i] * 5 - 5] < sec) {
                continue;
            }
            k = Rail_FindPart(r, rail, prev + 4, i, sec);
            if (k >= 0) {
                r->railTable = i;
                r->railPart = k;
                break;
            }
        }
        if (i >= g_RailCount) {
            goto off;
        }
        rail = (s32 *)g_Rails[r->railTable];
        p0 = rail + r->railPart * 5 + 1;
        p1 = p0 + 5;
        ang = ratan2(p1[0] - p0[0], p1[2] - p0[2]);
        d = ((ang - head) << 20) >> 20;
        side = d > 0 ? -1 : 1;
        if ((d < 0 ? -d : d) >= 0x156) {
            goto off;
        }
        e = ((ang - r->turn.vy) << 20) >> 20;
        if (e < 0) {
            e = -e;
        }
        if ((e < 0x401 ? e : 0x800 - e) >= 0x155) {
            st = Rail_PointBeside(p0, p1, prev + 4, a + 4);
        } else if (r->turning == 0) {
            hit = (pad ^ old) & pad;
            if ((hit & g_Buttons[13]) || (hit & g_Buttons[11])) {
                st = Rail_PointBeside(p0, p1, prev + 4, a + 4);
                if (st == 3) {
                    if (hit & g_Buttons[13]) {
                        st = 1;
                        r->turning = 1;
                    } else {
                        st = 2;
                        r->turning = 2;
                    }
                }
            }
        }
        if (st == 0) {
            goto off;
        }
        r->railPose = 0;
        r->railTilt = side;
    } else {
        rail = (s32 *)g_Rails[r->railTable];
        p0 = rail + r->railPart * 5 + 1;
        p1 = p0 + 5;
        ang = ratan2(p1[0] - p0[0], p1[2] - p0[2]);
    }

    /* on the rail */
    *(s32 *)(a + 0x50) = 0;
    *(s32 *)(b + 0x8) = 0x800;
    *(s16 *)(b + 0x14) = -1;
    *(s16 *)(b + 0x16) = 2;
    *(s32 *)(b + 0x0) = 0;
    *(s32 *)(b + 0x4) = 0;
    *(s32 *)(b + 0xC) = 0;
    *(s32 *)(b + 0x4C) = 0;
    *(s32 *)(b + 0x18) = 0;
    *(s32 *)(b + 0x54) = 0;
    *(s32 *)(b + 0x50) = 0;
    if (st == 3) {
        s = r->railTilt;
        k = s / 32;
        if (s != 0) {
            k += s < 0 ? -2 : 2;
        }
        if (pad & g_Buttons[2]) {
            k--;
            if (s >= 0) {
                k = -1;
            }
        } else if (pad & g_Buttons[3]) {
            k++;
            if (s <= 0) {
                k = 1;
            }
        } else if (k == 0) {
            if (old & g_Buttons[2]) {
                k = -1;
            } else if (old & g_Buttons[3]) {
                k = 1;
            }
        }
        r->railTilt = s + k;
    }
    r->railYaw = ang;
    k = Rail_Slide(p0, p1, a + 4, a + 4, speed);
    r->speed = speed;
    r->velocity[0] = (speed >> 6) * (rsin(k) >> 6);
    r->velocity[2] = (speed >> 6) * (rcos(k) >> 6);
    Ground_Find(a + 4, *(s16 *)(a + 0x14), a, 0);
    if (*(s16 *)(a + 0x14) >= 0) {
        h = Ground_Find(a + 4, *(s16 *)(a + 0x14), b, 1);
        if (*(s16 *)(b + 0x14) >= 0) {
            if (*(s16 *)(a + 0x16) != 0) {
                r->velocity[1] += r->push[1] / 30;
                *(s32 *)(a + 8) += (r->velocity[1] >> 4) / 30;
                if (*(s32 *)(a + 8) >= h) {
                    *(s16 *)(a + 0x16) = 0;
                }
            }
            if (*(s16 *)(a + 0x16) == 0) {
                *(s32 *)(a + 8) = h;
                r->velocity[1] = 0;
            }
            *(s32 *)(a + 0x50) = -2;
            *(s32 *)(b + 0x18) = -1;
        } else {
            d = *(s32 *)(a + 0x4C) - *(s32 *)(a + 8);
            if ((u32)(*(s16 *)(a + 0x16) - 1) < 2) {
                if (d <= 0) {
                    *(s16 *)(a + 0x16) = 0;
                }
            } else if (d > 100) {
                *(s16 *)(a + 0x16) = 2;
            } else {
                *(s16 *)(a + 0x16) = 0;
                if (d > 0) {
                    *(s32 *)(a + 8) = *(s32 *)(a + 0x4C) - (d >> 1);
                }
            }
            *(s32 *)(a + 0x50) = 0;
            r->velocity[1] = 0;
        }
        *(s32 *)(b + 8) = *(s32 *)(a + 8);
        *(s16 *)(b + 0x16) = *(s16 *)(a + 0x16);
        WALK_HITS(r, prev + 4, a + 4, *(s32 *)(a + 0x4C));
        WALK_REC(r, prev + 4, a + 4);
    } else {
        *(s32 *)(b + 0x18) = 0;
        *(S8006B29C_B *)a = *(S8006B29C_B *)prev;
    }
    if (*(s32 *)(a + 4) == p1[0] && *(s32 *)(a + 0xC) == p1[2]) {
        if (*(s16 *)(a + 0x16) == 0 &&
            r->railPart < g_RailLengths[r->railTable] - 2) {
            r->railPart++;
        } else {
            st = 0;
        }
    } else if (*(s16 *)(a + 0x16) == 0) {
        if (st == 3) { /* a grind begun with a button (1, 2) goes on */
            st = 0;
        }
        e = ((ang - r->turn.vy) << 20) >> 20;
        if (e < 0) {
            e = -e;
            r->railSide = 0;
        } else {
            r->railSide = -1;
        }
        if ((e < 0x401 ? e : 0x800 - e) >= 0x155) {
            st = 3;
            r->turn.vy = ((ang + (r->railSide == 0 ? 0x400 : -0x400)) << 20) >> 20;
        }
    }
    r->push[0] = 0;
    r->push[1] = 0;
    r->push[2] = 0;
    goto done;
off:
    Rider_MoveOnGround2(r, r->lean);
done:
    *(u16 *)&r->lastHit = *(u16 *)&r->hit;
    *(u16 *)&r->now.piece = *(u16 *)(a + 0x14);
    r->piece = (g_CoursePieces + *(s16 *)(a + 0x14) * 0x38);
    *(u16 *)&r->pieceTurn[0] = *(u16 *)(r->piece + 0xC);
    *(u16 *)&r->pieceTurn[1] = *(u16 *)(r->piece + 0xE);
    *(u16 *)&r->pieceTurn[2] = *(u16 *)(r->piece + 0x10);
    r->piecePos[0] = *(s32 *)r->piece;
    r->piecePos[1] = *(s32 *)(r->piece + 4);
    r->piecePos[2] = *(s32 *)(r->piece + 8);
    if (*(s32 *)(a + 0x50) == 0) {
        st = 0;
        r->railYaw = 0;
        r->railTilt = 0;
    }
    r->rail = st;
    *(u32 *)a = pad;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Grind2);
#endif
#undef WALK_HITS
#undef WALK_REC
