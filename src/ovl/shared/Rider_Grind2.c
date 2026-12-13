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

#ifdef NON_MATCHING
/* Rider_Grind for the other rider layouts.
   Rail grinding (state at rail: 0 off, 1/2 grinding, 3 turning on the
   rail). Off a rail, on the ground and on a course section a rail covers,
   find the rail point the rider is at; when the rail runs within 0x156 of
   the travel direction, either lock on at once (rider sideways to the
   rail) or, facing along it, when a grind button (railPose / turning) is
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
    RiderStep *a = &r->now;
    RiderStep *b = &r->slide;
    RiderStep *prev = &r->last;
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
            k = Rail_FindPart(r, rail, prev->pos, i, sec);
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
            st = Rail_PointBeside(p0, p1, prev->pos, a->pos);
        } else if (r->turning == 0) {
            hit = (pad ^ old) & pad;
            if ((hit & g_Buttons[13]) || (hit & g_Buttons[11])) {
                st = Rail_PointBeside(p0, p1, prev->pos, a->pos);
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
    a->unk50 = 0;
    b->pos[1] = 0x800;
    b->piece = -1;
    b->air = 2;
    b->keys = 0;
    b->pos[0] = 0;
    b->pos[2] = 0;
    b->height = 0;
    b->slope = 0;
    b->unk54 = 0;
    b->unk50 = 0;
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
    k = Rail_Slide(p0, p1, a->pos, a->pos, speed);
    r->speed = speed;
    r->velocity[0] = (speed >> 6) * (rsin(k) >> 6);
    r->velocity[2] = (speed >> 6) * (rcos(k) >> 6);
    Ground_Find(a->pos, a->piece, a, 0);
    if (a->piece >= 0) {
        h = Ground_Find(a->pos, a->piece, b, 1);
        if (b->piece >= 0) {
            if (a->air != 0) {
                r->velocity[1] += r->push[1] / 30;
                a->pos[1] += (r->velocity[1] >> 4) / 30;
                if (a->pos[1] >= h) {
                    a->air = 0;
                }
            }
            if (a->air == 0) {
                a->pos[1] = h;
                r->velocity[1] = 0;
            }
            a->unk50 = -2;
            b->slope = -1;
        } else {
            d = a->height - a->pos[1];
            if ((u32)(a->air - 1) < 2) {
                if (d <= 0) {
                    a->air = 0;
                }
            } else if (d > 100) {
                a->air = 2;
            } else {
                a->air = 0;
                if (d > 0) {
                    a->pos[1] = a->height - (d >> 1);
                }
            }
            a->unk50 = 0;
            r->velocity[1] = 0;
        }
        b->pos[1] = a->pos[1];
        b->air = a->air;
        WALK_HITS(r, prev->pos, a->pos, a->height);
        WALK_REC(r, prev->pos, a->pos);
    } else {
        b->slope = 0;
        *a = *prev;
    }
    if (a->pos[0] == p1[0] && a->pos[2] == p1[2]) {
        if (a->air == 0 &&
            r->railPart < g_RailLengths[r->railTable] - 2) {
            r->railPart++;
        } else {
            st = 0;
        }
    } else if (a->air == 0) {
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
    *(u16 *)&r->now.piece = *(u16 *)&a->piece;
    r->piece = (g_CoursePieces + a->piece * 0x38);
    *(u16 *)&r->pieceTurn[0] = *(u16 *)(r->piece + 0xC);
    *(u16 *)&r->pieceTurn[1] = *(u16 *)(r->piece + 0xE);
    *(u16 *)&r->pieceTurn[2] = *(u16 *)(r->piece + 0x10);
    r->piecePos[0] = *(s32 *)r->piece;
    r->piecePos[1] = *(s32 *)(r->piece + 4);
    r->piecePos[2] = *(s32 *)(r->piece + 8);
    if (a->unk50 == 0) {
        st = 0;
        r->railYaw = 0;
        r->railTilt = 0;
    }
    r->rail = st;
    *(u32 *)&a->keys = pad;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Grind2);
#endif
#undef WALK_HITS
#undef WALK_REC
