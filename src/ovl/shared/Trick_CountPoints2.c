/* for: bp omt sbc1 sbc2 tm */
extern s32 g_GrabPoints2[]; /* of each grab (14) */
extern u16 g_SpeedPoints2[]; /* by speed against top speed: per 10%, then per 5% */
extern u16 g_LandingPoints2[]; /* by the angle of the landing */
extern void Trick_LosePoints();
extern s32 Trick_AddUp();

#ifdef NON_MATCHING
/* The points of the jump v when rider r lands: how straight he lands after a
   spin, the two grabs (the second counts 1.5x), how long they were held, the
   length of the jump, the speed at the take-off, spins and flips. After a fall
   most of it is lost. Returns the sum. */
s32 Trick_CountPoints2(Rider *r, u8 *v) {
    s32 *pos = r->now.pos;
    s32 d, i, k, s, dx, dz, pct;

    if (r->spin != 0) {
        d = ((r->turn.vy - ratan2(r->velocity[0], r->velocity[2])) << 20) >> 20;
        if (d < 0) {
            d = -d;
        }
        if (d > 0x400) {
            d = 0x800 - d;
        }
        v[TRICK_LANDING] = g_LandingPoints2[d >> 7];
    } else {
        v[TRICK_LANDING] = 0;
    }
    for (i = 0; i < 2; i++) {
        s = r->grabs[i][1];
        if (s == 0) {
            s = r->grabs[i][0];
        }
        *(s16 *)(v + TRICK_GRAB1 + i * 2) = -1;
        if (s >= 0) {
            for (k = 0; k < 13; k++) {
                if (s == r->commands[k].trick) {
                    *(s16 *)(v + TRICK_GRAB1 + i * 2) = k;
                    break;
                }
            }
#ifdef PORT /* the new grabs (port/new_grabs.c) */
            if (k == GAME_GRABS && IS_PORT_GRAB(s)) {
                *(s16 *)(v + TRICK_GRAB1 + i * 2) = GAME_GRABS + s - PORT_GRAB_MOVE;
                s = port_grab_points(s - PORT_GRAB_MOVE);
            } else
#endif
            s = g_GrabPoints2[k];
            if (i != 0) {
                v[TRICK_GRABS + i] = s + s / 2;
            } else {
                v[TRICK_GRABS] = s;
            }
        }
    }
    v[TRICK_HOLD] = v[TRICK_GRABS] != 0 ? r->trickHeld + 0x14 : 0;
    dx = pos[0] - *(s32 *)(v + TRICK_FROM_X);
    dz = pos[2] - *(s32 *)(v + TRICK_FROM_Z);
    *(u16 *)(v + TRICK_LENGTH) = (u32)SquareRoot0(dx * dx + dz * dz) >> 8;
    pct = *(s32 *)(v + TRICK_TAKEOFF) * 100 / r->speeds.topSpeed;
    if (pct < 50) {
        k = pct / 10;
    } else {
        if (pct >= 99) {
            pct = 100;
        }
        k = (pct - 50) / 5 + 5;
    }
    v[TRICK_SPEED] = g_SpeedPoints2[k];
    s = r->halfTurns;
    *(s16 *)(v + TRICK_HALF_TURNS) = s;
    *(s16 *)(v + TRICK_SPIN) = (s >= 0 ? s : -s) * 25 * 2;
    v[TRICK_BACKSIDE] = (v[TRICK_FAKIE] == 0 ? -(s > 0) : s >> 31) & 0x1E;
    v[TRICK_ALLEYOOP] = 0;
    s = r->flips;
    *(s16 *)(v + TRICK_FLIPS) = s;
    *(s16 *)(v + TRICK_FLIP) = (s >= 0 ? s : -s) * 25 * 8;
    if (r->halfTurns != 0 && r->flips != 0) {
        *(s16 *)(v + TRICK_BOTH) = *(s16 *)(v + TRICK_WOUND_UP) != 0 ? 100 : 50;
    }
    if (r->fall != 0) {
        Trick_LosePoints(v);
    }
    return Trick_AddUp(v);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Trick_CountPoints2);
#endif
