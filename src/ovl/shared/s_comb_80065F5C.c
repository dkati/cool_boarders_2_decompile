/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#define I8(p, o) (*((u8 *)(p) + (o)))
#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
/* what differs between the overlays */
#if OVL_RIDER == 0
#define CHOOSE_TRICK s_comb_8006A288
#define PUSH s_comb_80062E8C
#define JUMP s_comb_80062C94
#define STEP_1 s_comb_800622D8
#define MOVE s_comb_80062694
#define STOP s_comb_80062CF8
#define COLLIDE s_comb_8006CB0C
#define EDGE s_comb_80062978
#define POINTS s_comb_80069E00
#define LEAN s_comb_80062B2C
#define COMBOS sd_comb_8009A568
#else
#define CHOOSE_TRICK s_bp_80069028
#define PUSH s_bp_80061E1C
#define JUMP s_bp_80061C24
#define STEP_1 s_bp_800612DC
#define MOVE s_bp_80061698
#define STOP s_bp_80061C88
#define COLLIDE s_bp_8006B29C
#define EDGE s_bp_80061908
#define POINTS s_bp_80068BA0
#define LEAN s_bp_80061ABC
#define COMBOS sd_bp_80097C10
#endif
#if defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_SBC1)
#define KEEP_LEAN   /* the lean is used whole, and kept in the air */
#define DRAW_LEAN s_omt_80068814
#elif OVL_RIDER == 0
#define DRAW_LEAN s_comb_800699A0
#else
#define DRAW_LEAN s_bp_80068770
#endif
#if OVL_RIDER == 0 || defined(OVL_BP) || defined(OVL_HP)
#define SAY Rider_Cry
#else
#define SAY s_omt_80068C64
#endif
/* Voices: from VOICE on, 3 for a grab, 2 for a combo, then the falls. Tunes
   by kind of fall, and by points (5 from TUNE_POINTS on, then one for none). */
#if defined(OVL_COMB)
#define VOICE 0x1D
#define VOICE_SIT 0x43
#define TUNE_FALL 0x1A
#define TUNE_DIVE 0x1B
#define TUNE_HIT 0xF
#define TUNE_POINTS 6
#elif defined(OVL_FREE) || defined(OVL_BP)
#define VOICE 0x1D
#define TUNE_FALL 0x18
#define TUNE_DIVE 0x19
#define TUNE_HIT 0xE
#ifdef OVL_FREE
#define TUNE_POINTS 5
#endif
#elif defined(OVL_HP)
#define VOICE 0x31
#define VOICE_SIT -0xC
#define VOICE_HIT -0xB
#define TUNE_FALL 0x2D
#define TUNE_DIVE -1
#define TUNE_HIT -1
#elif defined(OVL_SBC2)
#define VOICE 0x27
#define TUNE_FALL 0x1F
#define TUNE_DIVE 0x20
#define TUNE_HIT 5
#elif defined(OVL_TM)
#define VOICE 0x10
#define TUNE_FALL 8
#define TUNE_DIVE 9
#define TUNE_HIT 0xA
#define TUNE_POINTS 3
#elif defined(OVL_VS)
#define VOICE 0xF
#define TUNE_FALL 0xC
#define TUNE_DIVE 0xD
#define TUNE_HIT 3
#else
#define VOICE 0x25
#define TUNE_FALL -1
#define TUNE_DIVE -1
#define TUNE_HIT -1
#endif
#define VOICE_COMBO (VOICE + 3)
#define VOICE_FALL (VOICE + 5)
#ifndef VOICE_HIT
#define VOICE_HIT (VOICE + 7)
#endif
#ifndef VOICE_SIT
#define VOICE_SIT (VOICE + 8)
#endif
extern s16 CHOOSE_TRICK();
extern void PUSH();
extern void JUMP();
extern void STEP_1();
extern void MOVE();
extern void STOP();
extern void COLLIDE();
extern s32 EDGE();
extern s32 POINTS();
extern s32 LEAN();
extern void DRAW_LEAN();
extern void SAY();
extern void Speaker_Say(); /* start a tune */
extern void s_comb_8006A4F8();
extern s16 s_comb_80065BA8();
extern void s_comb_80065968();
extern void s_comb_8006A874();
extern void s_comb_80060BD8();
extern void SoundQueue_AddEffect();
extern int rand();
extern long SquareRoot0();
extern s16 COMBOS[];            /* pairs of tricks that go together, 0 ends */
extern s16 sd_comb_8009A5EC[];  /* 3 voices for a jump with a spin */
extern s32 sd_comb_8009893C;    /* turning per frame held: edge, plain */
extern s32 sd_comb_80098938;
extern s32 sd_comb_800A5AE4;
extern s32 sd_comb_800A5D40;
extern s32 sd_comb_800A5DA0;
#if !defined(OVL_HP) && !defined(OVL_VS)
extern void s_comb_8007A218();
#endif
#ifdef OVL_HP
extern s16 D_8009BC0C;          /* which wall of the pipe */
extern u16 D_8009A868;
extern u8 D_8009A86C[], D_8009A87C[];
extern void func_80069A4C();
extern void func_8006A0B4();
extern void Sound_PlayEffect();
extern void Speech_Say();
extern long SquareRoot12();
#endif
#ifdef OVL_TM
extern s32 func_8007428C();
extern void func_80069738();
extern u32 s_comb_8005B968(u32 n, s32 mode);
#endif
/* what each button does: masks set by the options */
extern u16 sd_comb_8009FF58[16];
#define KEY_UP sd_comb_8009FF58[0]
#define KEY_DOWN sd_comb_8009FF58[1]
#define KEY_LEFT sd_comb_8009FF58[2]
#define KEY_RIGHT sd_comb_8009FF58[3]
#define KEY_JUMP sd_comb_8009FF58[5]
#define KEY_EDGE sd_comb_8009FF58[6]
#define KEY_10 sd_comb_8009FF58[10]
#define KEY_TURN_R sd_comb_8009FF58[11]
#define KEY_TURN_L sd_comb_8009FF58[13]
#define KEY_15 sd_comb_8009FF58[15]

/* parts of the rider */
#define AIR I16(r, 0x3E)        /* 0 = on the ground */
#define WAS_AIR I16(r, 0x96)    /* the same, one frame ago */
#define YAW I16(r, 0x1DA)
#define JUMPING I16(r, 0x1A)    /* 1 = crouching, 2 = ready, 3 and 4 = off, 5 = trick */
#define ANIM (r + 0x1E4)
#define FRAMES_LEFT I32(r, 0x6C0) /* ANIM + 0x4DC, -1 = it is over */
#define POSE I32(r, 0x6C4)
#define FRAME I32(r, 0x6C8)
#define PLAY I32(r, 0x6CC)
#define LIMITS (r + 0x6DC)
#define FALL_KIND I32(r, 0x734)
#define FALL_LEFT I32(r, 0x738)
#define WOBBLE I16(r, 0x740)    /* frames left before a dive, its sign the side */
#define FLIP I32(r, 0x744)
#define SPIN I32(r, 0x748)
#define FLIP_LEFT I16(r, 0x75C)
#define SPIN_LEFT I16(r, 0x75E)
#define TRACK (r + RO(0x854))   /* the jump being made, 0x34 bytes */
#define WAITING I32(r, RO(0x88C))
#define BOARD (*(u8 **)(r + RO(0xC38)))
#define TRICK(slot, i) I16(r, RO(0xC42) + (slot) * 4 + (i) * 2)
#define SECOND(slot) I16(r, RO(0xC4A) + (slot) * 2)
#define LET_GO I16(r, RO(0xC50))
#define JUST I16(r, RO(0xC52))
#define SWITCH I16(r, RO(0xC54)) /* 0 or 0x2A: added to the pose */
#define TILT I16(r, RO(0xCB0))
#define SPEED I32(r, RO(0x48F8))
#define RAIL I16(r, RO(0x4906)) /* 3 = sliding along something, 1 and 2 = turning off it */
#define TURNING I16(r, RO(0x491A))
#define WRAP(a) ((s32)((u32)(a) << 20) >> 20)
/* heard: the rider of a person, and not in a replay */
#define HEARD (w->demo == 0 && w->pad != 0)


#ifdef NON_MATCHING
typedef struct { s32 w[13]; } S80065F5C_T;
typedef struct { s32 w[22]; } S80065F5C_H;
/* what the parts of s_comb_80065F5C share */
typedef struct {
    s32 keys, old, hit;     /* buttons now, before, just pressed */
    s32 speed;              /* at the start of the frame */
    s32 slot;               /* which of the two tricks of a jump */
    s32 grab;               /* trick the buttons ask for */
    s32 fell;               /* a fall was already counted this frame */
    s32 turn_held, edge_held; /* frames turning, < 0 = left */
    s32 now;                /* pose shown now, without SWITCH */
    s32 low, high;          /* the same from 0x26 on: remainder and half */
    s32 pose, mode, to;     /* next pose, and how to change to it */
    s32 demo, pad, voice;
} S80065F5C;

/* The rider falls: kind 1 to 3 (0x738), what 0 to 4 (0x734). */
static void _rider_falls(u8 *r, s32 kind, s32 what) {
    s32 pad;

    if (FALL_LEFT == 0) {
        FALL_LEFT = kind;
        FALL_KIND = what;
        I32(r, RO(0x48FC)) = SPEED;
        if (I16(r, RO(0x4918)) != 0 && **(s16 **)(r + 0x6D8) != 3) {
            I16(r, RO(0xCD6))++;
        }
    }
    pad = I8(r, RO(0x491F));
    if (pad != 0) {
        SoundQueue_AddEffect(7, pad);
    }
}

/* 35 % of the speed is left, along the direction of movement */
static void _rider_slows(u8 *r, s32 way) {
    YAW = way;
    I32(r, RO(0x48E8)) = I32(r, RO(0x48E8)) * 0x23 / 100;
    I32(r, RO(0x48EC)) = I32(r, RO(0x48EC)) * 0x23 / 100;
    I32(r, RO(0x48F0)) = I32(r, RO(0x48F0)) * 0x23 / 100;
    SPEED = SPEED * 0x23 / 100;
}

/* How fast the rider can turn: less at speed. */
static s32 _rider_turn_limit(u8 *lim, s32 speed) {
    s32 slow = I32(lim, 0x28), fast = I32(lim, 0x24), least = I32(lim, 0x2C);
    s32 range;

    if (speed < slow) {
        return 0x71;
    }
    if (speed >= fast) {
        return least;
    }
    range = 0x71 - least;
    if (range < 0) {
        range = 0;
    }
    return range * ((fast - speed) >> 6) / ((fast - slow) >> 6) + least;
}

/* Left and right: counts the frames held, returns the turn of this frame. */
static s32 _rider_steer(u8 *r, S80065F5C *w, s32 *held, s32 rate, s32 edge) {
    s32 way = I16(r, RO(0xC3C));
    s32 turn = 0, n, max;

    if (way >= 0 && (w->keys & KEY_RIGHT) && !(w->old & KEY_LEFT)) {
        if (*held > 0) {
            n = *held * rate;
            max = edge ? 0x71 : _rider_turn_limit(LIMITS, w->speed);
            turn = max < n ? max : n;
        }
        ++*held;
    } else if (*held > 0) {
        *held = 0;
    }
    if (way <= 0 && (w->keys & KEY_LEFT) && !(w->old & KEY_RIGHT)) {
        if (*held < 0) {
            n = *held * rate;
            max = edge ? -0x71 : -_rider_turn_limit(LIMITS, w->speed);
            turn = n < max ? max : n;
        }
        --*held;
    } else if (*held < 0) {
        *held = 0;
    }
    return turn;
}

/* One button of a spin or flip being wound up before the jump. */
static void _rider_wind(u8 *r, S80065F5C *w, s32 key, s32 *count, s32 step) {
    if ((w->keys & key) && (w->old & key)) {
        if (I32(LIMITS, 0x28) < w->speed) {
            *count += step;
        }
    } else if (*count * step > 0) {
        *count = 0;
    }
}

/* Crouch, jump and leave the ground. */
static void _rider_jump(u8 *r, S80065F5C *w) {
#ifdef OVL_HP
    s32 no_push = -1;
#else
    s32 no_push = -(I16(r, 0x730) == 0x1E);
#endif
    s32 n;

    if (!(w->keys & KEY_EDGE) && (u32)(JUMPING - 1) >= 2) {
        if (AIR == 0) {
            n = I32(r, RO(0xC5C)); /* leaning forward > 0, back < 0 */
            if (w->keys & KEY_UP) {
                I32(r, RO(0xC5C)) = n >= 0 ? n + 1 : 1;
            } else if (w->keys & KEY_DOWN) {
                I32(r, RO(0xC5C)) = n <= 0 ? n - 1 : -1;
            } else {
                I32(r, RO(0xC5C)) = 0;
            }
        }
    } else {
        I32(r, RO(0xC5C)) = 0;
    }
    if (JUMPING == 2 && I32(r, 0x754) != 0 && !(w->keys & KEY_JUMP)) {
        JUMPING = 3;
        I16(r, 0x1C) = 0;
    }
    switch (JUMPING) {
    case 2:
        if (I32(r, 0x754) == 0) {
            JUMPING = 0;
        } else {
            I32(r, 0x754)++; /* the button is still held, see above */
        }
        break;
    case 3:
        if (WAS_AIR == 0) {
            if (no_push == 0 && w->speed <= 0x8FC8) {
                PUSH(r, 0);
                PUSH(r, 0);
            }
            if (I16(r, 0x1C) == 0) {
                JUMP(r, 0);
                I16(r, 0x1C) = -1;
                if (w->demo <= 0) {
                    SoundQueue_AddEffect(3, w->pad);
                }
            }
            AIR = 2;
            if (SPIN != 0 || FLIP != 0) {
                n = sd_comb_8009A5EC[rand() % 3];
                if (HEARD) {
                    SAY(n, w->voice);
                }
            }
        }
        break;
    case 4:
        if (no_push == 0 && w->speed <= 0x8FC8) {
            PUSH(r, 0);
            PUSH(r, 0);
        }
        JUMP(r, 1);
        AIR = 1;
        JUMPING = 0;
        if (w->demo <= 0) {
            SoundQueue_AddEffect(3, w->pad);
        }
        break;
    }
}

/* Turning on the snow, spinning and flipping in the air. */
static void _rider_turn(u8 *r, S80065F5C *w) {
    s32 turn, n, v;

    if (w->keys & KEY_EDGE) {
        if ((w->turn_held > 0 && (w->keys & KEY_RIGHT)) || (w->turn_held < 0 && (w->keys & KEY_LEFT))) {
            w->to = 6;
        }
        w->turn_held = 0;
        turn = _rider_steer(r, w, &w->edge_held, sd_comb_8009893C, 1);
    } else {
        if ((w->edge_held > 0 && (w->keys & KEY_RIGHT)) || (w->edge_held < 0 && (w->keys & KEY_LEFT))) {
            w->to = 6;
        }
        w->edge_held = 0;
        turn = _rider_steer(r, w, &w->turn_held, sd_comb_80098938, 0);
    }
    if (AIR == 0) {
        n = I32(r, 0x24);
        if (SWITCH == 0) {
            n = -n;
        }
        if ((n < 0 && turn < 0) || (n > 0 && turn > 0)) {
            if (n < 0) {
                n = -n;
            }
            if (n > 0x200) {
                n = 0x200;
            }
            turn += (turn * n) >> 9;
        }
        if (I32(r, RO(0xC5C)) < 0) {
            turn >>= 2;
        }
    } else if (SPIN != 0) {
        n = SPIN;
        if (n >= -100 && n <= 100) {
            n /= 10;
        } else if (n >= 0) {
            n = SquareRoot0(n);
        } else {
            n = -SquareRoot0(-n);
        }
        n = n * I32(BOARD, 4) / 0x1000;
        turn += (TILT != 0 ? n * 3 : n * 7) * 4;
        if (SPIN > 0 && turn < 0) {
            turn = 1;
        } else if (SPIN < 0 && turn > 0) {
            turn = -1;
        }
        I32(r, 0x7A4) += turn;
        I32(r, 0x750) = (I32(r, 0x7A4) + 0x200) >> 11; /* half turns */
    }
    if (RAIL == 0) {
        YAW += turn;
    }
    if (AIR != 0) {
        n = FLIP;
        if (n != 0) {
            n = n >= 0 ? SquareRoot0(n) : -SquareRoot0(-n);
            if (SWITCH != 0) {
                n = -n;
            }
            n = n * 12 * I32(BOARD, 4) / 0x1000;
            v = I32(r, 0x7A8);
            v = SWITCH != 0 ? v - n : v + n;
            I32(r, 0x7A8) = v;
            I32(r, 0x74C) = v >= 0 ? (v + 0x400) >> 12 : -((0x400 - v) >> 12); /* full flips */
        }
        TILT += n;
    }
    TILT = WRAP(TILT);
    if (AIR == 0 && RAIL == 0) {
        if (w->keys & KEY_EDGE) {
            EDGE(r, I32(LIMITS, 0x34), I32(LIMITS, 0x38));
        } else {
            EDGE(r, I32(LIMITS, 0x2C), I32(LIMITS, 0x30));
        }
    }
}

/* The jump is over: points, and the tricks go to the list of the run. */
static void _rider_scores(u8 *r, S80065F5C *w) {
    u8 *t = TRACK, *list;
    s32 tune = -1, n;

    if (FALL_LEFT != 0) {
        I32(r, RO(0x7DC)) = -1;
    } else if (I8(t, 4) != 0 || I16(t, 0xA) != 0 || I16(t, 0xC) != 0) {
        n = I32(t, 0x14);
#ifdef OVL_HP
        tune = n < 0x1F4 ? 0x23 : n < 0x258 ? 0x24 : n < 0x2BC ? 0x25 : n < 0x320 ? 0x26
             : n < 0x384 ? 0x27 : n < 0x3E8 ? 0x28 : 0x29;
#elif defined(TUNE_POINTS)
        tune = TUNE_POINTS + (n < 0x258 ? 0 : n < 0x2BC ? 1 : n < 0x320 ? 2 : n < 0x384 ? 3 : 4);
#endif
        I32(r, RO(0x7DC)) = 1;
    } else {
#ifdef TUNE_POINTS
        tune = TUNE_POINTS + 5;
#endif
        I32(r, RO(0x7DC)) = 0;
        I32(t, 0x14) = 0;
        I16(t, 0x26) = 0;
    }
#ifdef OVL_HP
    if (I16(t, 0x26) == -1 && HEARD) {
        func_80069A4C(t);
        if (I32(t, 0x14) >= 0x384) {
            Sound_PlayEffect(0x1A, w->pad);
        }
    }
    func_8006A0B4(D_8009A86C, D_8009A87C);
    D_8009A868++;
    if (tune >= 0 && w->demo == 0) {
        Speech_Say(tune);
    }
#else
#ifdef OVL_TM
    if (func_8007428C(sd_comb_800A5D0C[0], t, w->pad) == -1) {
        s_comb_8005B968(0x2710, 1);
    } else if (tune >= 0) {
        tune = 8;
    }
#endif
    if (tune >= 0 && HEARD) {
        Speaker_Say(tune);
    }
#endif
    I32(r, 0x7B0) = 0x5A;
    I16(r, 0x7B4) = -0x400;
    n = I16(r, RO(0x88A));
    list = *(u8 **)(r + RO(0x850));
    if (n < I16(r, RO(0x888)) && list != 0) {
        if (w->demo >= 0) {
            ((S80065F5C_T *)list)[n] = *(S80065F5C_T *)t;
            I16(r, 0x76C) += I32(t, 0x14);
        }
        I16(r, RO(0x88A))++;
        I32(r, RO(0x7D8)) = 0;
        I32(r, RO(0x814)) = 0;
#ifdef OVL_TM
        func_80069738(r);
#endif
    }
    WAITING = 0;
}

/* The first frame on the ground. off = direction of movement against the
   board, way = direction of movement. */
static void _rider_lands(u8 *r, S80065F5C *w, s32 off, s32 way) {
    s32 n, i, j;

#ifdef OVL_HP
    n = YAW;
    if (D_8009BC0C == 1) {
        n = -n;
    }
    if (n < 0) {
        n += 0x800;
    }
    i = I32(r, RO(0x48F0));
    i = i != 0 ? ratan2(I32(r, RO(0x48EC)), -i) : 0x400;
    I32(TRACK, 0x2C) = WRAP(n - i);
#endif
    if (PLAY != 3 && (u32)(w->now - 0x17) < 0xD) { /* still holding a trick */
        YAW = way;
        I32(r, RO(0x81C)) = 0x3C;
        if (w->fell == 0) {
            _rider_falls(r, 3, 0);
            w->fell = -1;
        }
    }
    if (I16(r, RO(0xC3E)) >= 0x1F && I32(LIMITS, 0x28) < SPEED) {
        n = off < 0 ? -off : off;
        if (n > 0x400) {
            n = 0x800 - n;
        }
        if (n + I16(BOARD, 8) >= I32(LIMITS, 0x3C)) { /* too far across */
            I32(r, RO(0x81C)) = 0x3C;
            if (w->fell == 0) {
                _rider_falls(r, 3, 0);
                w->fell = -1;
            }
            _rider_slows(r, way);
        }
        I16(r, RO(0xC40)) = 0;
    } else {
        I16(r, RO(0xC40)) = -1;
    }
    if (WOBBLE != 0 || (u16)(TILT + 0x400) > 0x800) { /* upside down */
        I32(r, RO(0x81C)) = 0x3C;
        if (w->fell == 0) {
            if (WOBBLE != 0) {
                _rider_falls(r, 1, WOBBLE > 0 ? 2 : 1);
            } else {
                _rider_falls(r, 3, 0);
            }
            w->fell = -1;
        }
        _rider_slows(r, way);
    }
#ifdef OVL_HP
    I16(TRACK, 0x30) = D_8009BC0C;
#endif
    I32(TRACK, 0x14) = POINTS(r, TRACK);
    if (WAITING != 0) {
        _rider_scores(r, w);
    }
    I16(r, 0x7C2) = 0;
    I32(r, 0x754) = 0;
    SPIN = 0;
    FLIP = 0;
    TILT = 0;
    I32(r, 0x7A4) = 0;
    I32(r, 0x7A8) = 0;
    JUMPING = 0;
    SPIN_LEFT = -1;
    FLIP_LEFT = -1;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            I16(r, 0x77E + i * 0x18 + j * 0xC) = 0;
        }
    }
    I16(r, RO(0x4904)) = 0;
    if (WAS_AIR == 2) {
        I32(*(u8 **)(r + 0x6D8), 0x190) = 0x1E;
    }
    I16(r, 0x72E) = s_comb_80065BA8(LIMITS, I16(r, 0x72C));
    n = I16(r, RO(0xC3E)) * 4 + 0x30;
    if (n > 0xFF) {
        n = 0xFF;
    }
    if (w->demo <= 0 && w->pad != 0) {
        SoundQueue_AddEffect(I32(LIMITS, 0x4C), n);
    }
}

/* Frames a spin or flip still goes on; it starts with 30 at least. */
static s32 _rider_start_spin(s32 *count) {
    s32 n = *count;

    if (n > 0) {
        if (n < 0x1E) {
            n = 0x1E;
        }
    } else if (n >= -0x1D) {
        n = -0x1E;
    }
    *count = n;
    if (n < 0) {
        n = -n;
    }
    return n != 0 ? n / 10 + 1 : -1;
}

/* The first frame in the air: an empty record of the jump. */
static void _rider_takes_off(u8 *r, S80065F5C *w) {
    u8 *t = TRACK;
    s32 spins = 0;

    I16(r, 0x7B6) = 0x3C;
    I16(r, 0x7B8) = 0x400;
    I16(r, 0x7C4) = 0;
    I32(r, 0x750) = 0;
    I32(r, 0x74C) = 0;
    I32(r, 0x758) = 0;
    if (I16(r, 0x77E) != 0 || I16(r, 0x78A) != 0) {
        SPIN_LEFT = _rider_start_spin(&SPIN);
        spins = -1;
    }
    if (I16(r, 0x796) != 0 || I16(r, 0x7A2) != 0) {
        FLIP_LEFT = _rider_start_spin(&FLIP);
        spins = -1;
    }
    PLAY = 1;
    if (TURNING == 0) {
        JUMPING = 3;
        I16(r, 0x1C) = -1;
    }
    I8(t, 4) = 0;
    I8(t, 5) = 0;
    I8(t, 3) = 0;
    I8(t, 6) = 0;
    I8(t, 2) = 0;
    I8(t, 7) = 0;
    I8(t, 8) = 0;
    I16(t, 0xA) = 0;
    I16(t, 0xC) = 0;
    I16(t, 0xE) = 0;
    I16(t, 0x10) = 0;
    I32(t, 0x14) = 0;
    I16(t, 0x1C) = -1;
    I16(t, 0x1E) = -1;
    I16(t, 0x20) = 0;
    I16(t, 0x22) = 0;
    I16(t, 0x30) = 0;
    I16(t, 0x24) = spins;
    I16(t, 0x26) = -1;
#ifdef OVL_HP
    I32(t, 0x18) = SquareRoot12((w->speed >> 6) * (w->speed >> 6)
                                + (I32(r, RO(0x48EC)) >> 6) * (I32(r, RO(0x48EC)) >> 6));
    I32(t, 0x28) = 0; /* height */
    I32(t, 0x2C) = 0;
#else
    I32(t, 0x18) = w->speed;
    I32(t, 0x28) = I32(r, 0x2C);
    I32(t, 0x2C) = I32(r, 0x34);
#endif
    I8(t, 1) = SWITCH != I32(r, RO(0xC58)) ? 0x28 : 0;
}

/* A fall: which pose, and the wound up spins are lost. */
static void _rider_fall_pose(u8 *r, S80065F5C *w) {
    switch (FALL_KIND) {
    case 1:
        w->pose = 0xA;
        if (HEARD && w->now == 0xA && FRAME == 0x14) {
            SAY(VOICE_FALL, w->voice);
        }
        break;
    case 2:
        w->pose = 0xB;
        if (HEARD && w->now == 0xB && FRAME == 0x14) {
            SAY(VOICE_FALL, w->voice);
        }
        break;
    case 3:
    case 4:
        if (AIR == 0 && FALL_LEFT == 1) {
            w->pose = 0xF;
            if (HEARD && FRAME == 1) {
                SAY(VOICE_SIT, w->voice);
            }
        } else {
            w->pose = FALL_KIND == 3 ? 9 : 0xE;
        }
        break;
    default:
        if (AIR == 0 && FALL_LEFT == 1) {
            w->pose = 8;
        } else {
            w->pose = 7;
            w->mode = 2;
        }
        break;
    }
    I32(r, 0x754) = 0;
    SPIN = 0;
    FLIP = 0;
    WOBBLE = 0;
    I16(r, 0x742) = 0;
}

/* Losing balance: the other direction saves the rider, else it is a dive. */
static void _rider_wobble(u8 *r, S80065F5C *w) {
    s32 n = WOBBLE;
    s32 right = n > 0;

    if (w->hit & (right ? KEY_LEFT : KEY_RIGHT)) {
        WOBBLE = 0;
        I16(r, 0x742) = 0;
        if (AIR != 0 && TRICK(w->slot, 0) != 0) {
            w->pose = 6;
            JUST = 0;
            LET_GO = 1;
        }
        return;
    }
    WOBBLE = right ? n - 1 : n + 1;
    if (WOBBLE != 0) {
        w->pose = right ? 0xD : 0xC;
        return;
    }
    I32(r, RO(0x81C)) = 0x3C;
    w->pose = right ? 0xB : 0xA;
    if (w->fell == 0) {
        _rider_falls(r, 1, right ? 2 : 1);
    }
}

/* Is the trick `next` a combo with `first`? */
static s32 _rider_combo(s32 first, s32 next) {
    s16 *p;

    for (p = COMBOS; p[0] != 0; p += 2) {
        if (p[1] == next) {
            return p[0] == first;
        }
    }
    return 0;
}

/* The pose of a spin or flip; returns 1 if there is one. */
static s32 _rider_spin_pose(u8 *r, S80065F5C *w) {
    s32 any = 0;

    if (SPIN != 0 && SPIN_LEFT >= 0) {
        w->pose = SPIN > 0 ? 0x11 : 0x10;
        any = 1;
    }
    if (FLIP != 0 && FLIP_LEFT >= 0) {
        w->pose = FLIP > 0 ? 0x12 : 0x13;
        any = 1;
    }
    return any;
}

/* The pose in the air: spins, or up to two tricks of two parts each. */
static void _rider_air_pose(u8 *r, S80065F5C *w) {
    s32 slot = w->slot, part, combo = 0;

    if (TRICK(slot, 0) == 0) {
        if (w->grab != 0) { /* the first trick of this jump */
            w->pose = w->grab;
            TRICK(slot, 0) = w->grab;
            JUST = -1;
            if (HEARD) {
                SAY(rand() % 3 + VOICE, w->voice);
            }
        } else {
            w->pose = 6;
            if (_rider_spin_pose(r, w)) {
                w->mode = PLAY;
                if (w->mode == 0 || w->mode == 2) {
                    w->mode = 1;
                }
            }
        }
        return;
    }
    if (JUST != 0) {
        if (w->grab != TRICK(slot, 0)) {
            JUST = 0;
        }
        w->pose = FRAMES_LEFT;
        if (w->pose < 0) {
            I32(r, 0x758)++;
        }
        return;
    }
    if (w->grab != 0 && LET_GO == 0) {
        if (TRICK(slot, 1) == 0 && _rider_combo(TRICK(slot, 0), w->grab)) {
            combo = -1;
            TRICK(slot, 1) = w->grab;
            if (HEARD) {
                SAY(rand() % 2 + VOICE_COMBO, w->voice);
            }
        }
        if (!combo && slot == 0 && w->grab != TRICK(0, 0) && w->grab != TRICK(0, 1)) {
            if (TRICK(1, 0) == 0) {
                TRICK(1, 0) = w->grab;
                if (HEARD) {
                    SAY(rand() % 3 + VOICE, w->voice);
                }
            } else if (TRICK(1, 1) == 0 && _rider_combo(TRICK(1, 0), w->grab)) {
                TRICK(1, 1) = w->grab;
                if (HEARD) {
                    SAY(rand() % 2 + VOICE_COMBO, w->voice);
                }
            }
        }
    }
    part = SECOND(slot);
    if (w->now == TRICK(slot, part) && FRAMES_LEFT == -1) { /* it is done: the next? */
        if (LET_GO != 0) {
            if (part != 0) {
                SECOND(slot) = 0;
            } else {
                LET_GO++;
            }
        } else if (part == 0 && TRICK(slot, 1) != 0) {
            SECOND(slot) = 1;
            I32(r, 0x758) = 0;
        } else if (slot == 0 && TRICK(1, 0) != 0) {
            w->slot = slot = 1;
            SECOND(0) = 0;
            I32(r, 0x758) = 0;
        } else if (w->grab != TRICK(slot, part)) {
            LET_GO = 1;
        }
    }
    if (LET_GO == 0 && FRAMES_LEFT < 0) {
        I32(r, 0x758)++; /* frames it is held */
    }
    if (PLAY == 3 && w->now == 0x18 && FRAME == 4) {
        LET_GO = 2;
    }
    if (LET_GO == 0 || LET_GO == 1) {
        if (LET_GO == 1) {
            w->mode = 3;
        }
        w->pose = TRICK(slot, SECOND(slot));
    } else {
        w->pose = 6;
        I16(r, 0x7C2) = 0;
    }
}

/* The pose on the ground. */
static void _rider_ground_pose(u8 *r, S80065F5C *w) {
    s32 lean;

    if (WAS_AIR != 0) {
        w->pose = 2;
        return;
    }
    if (w->now != 2 || I16(r, RO(0xC40)) != 0) {
        if (w->turn_held != 0) {
            w->pose = w->turn_held > 0 ? 0x29 : 0x28;
            return;
        }
        if (w->edge_held != 0) {
            w->pose = w->edge_held > 0 ? 0x27 : 0x26;
            return;
        }
    }
    if (w->now == 2) {
        w->pose = FRAMES_LEFT == -1 ? 3 : 2;
        return;
    }
    if (w->now == 3 && FRAMES_LEFT != -1) {
        w->pose = 3;
        return;
    }
    lean = I32(r, RO(0xC5C));
    if (lean != 0) {
        w->pose = lean > 0 ? 0x2A : 0x2B;
        w->mode = 1;
    } else if (w->low >= 0 && w->high >= 0) {
        if (FRAMES_LEFT != -1 || (PLAY != 3 && w->now != 3)) {
            w->pose = w->now;
            w->mode = 3;
        }
    } else if ((u32)(RAIL - 1) >= 2) {
        switch (TURNING) { /* turning the board round */
        case 0:
        case 3:
        case 4:
            if ((w->hit & KEY_TURN_L) && TURNING != 4) {
                TURNING = 1;
            }
            if ((w->hit & KEY_TURN_R) && TURNING != 3) {
                TURNING = 2;
            }
            break;
        case 1:
            if (w->hit & KEY_TURN_R) {
                TURNING = 3;
            }
            break;
        default:
            if (w->hit & KEY_TURN_L) {
                TURNING = 4;
            }
            break;
        }
    }
}

/* Turning off the rail one is sliding along, to the left or the right. */
static void _rider_off_rail(u8 *r, S80065F5C *w) {
    s32 side = I16(r, RO(0x490E)), off = 0, yaw;

    if (w->hit & KEY_TURN_L) {
        POSE = 1;
        off = 1;
        if (side == 0) {
            w->pose = 0x14;
            w->to = 8;
            w->mode = 1;
            SWITCH = 0;
            TURNING = 1;
        } else {
            w->pose = 0x16;
            w->to = 0;
            w->mode = 3;
            SWITCH = 0x2A;
            s_comb_80065968(ANIM, 0x16, 1, I32(ANIM, 0x20C));
            POSE = 0x16;
            TURNING = 4;
        }
        RAIL = 1;
    }
    if (w->hit & KEY_TURN_R) {
        POSE = 1;
        off = 1;
        if (side == 0) {
            w->pose = 0x3F;
            w->to = 8;
            w->mode = 1;
            SWITCH = 0x2A;
            TURNING = 2;
        } else {
            w->pose = 0x40;
            w->to = 0;
            w->mode = 3;
            SWITCH = 0;
            s_comb_80065968(ANIM, 0x40, 1, I32(ANIM, 0x2B4));
            POSE = 0x40;
            TURNING = 3;
        }
        RAIL = 2;
    }
    if (off) {
        yaw = I16(r, RO(0x490A));
        if ((side == 0) == (SWITCH == 0)) {
            yaw += 0x800;
        }
        YAW = WRAP(yaw);
    }
}

/* The pose while sliding along a rail. */
static void _rider_rail_pose(u8 *r, S80065F5C *w) {
    s32 side = I16(r, RO(0x490E)), tilt = I16(r, RO(0x490C));

    if (side == 0) {
        SWITCH = tilt >= 0 ? 0x2A : 0;
        w->pose = tilt >= 0 ? 0x56 : 0x57;
    } else {
        SWITCH = tilt >= 0 ? 0 : 0x2A;
        w->pose = tilt >= 0 ? 0x58 : 0x59;
    }
    if ((w->keys & (tilt >= 0 ? KEY_LEFT : KEY_RIGHT)) || I16(r, RO(0x4910)) == 0) {
        if ((PLAY == 3 && FRAMES_LEFT > 0) || (PLAY == 1 && FRAMES_LEFT < 0)) {
            w->mode = 3;
        } else {
            w->mode = 1;
            I16(r, RO(0x4910)) = -1;
        }
        if (w->pose != POSE) {
            FRAMES_LEFT = -1;
            w->mode = 1;
        }
    } else {
        w->mode = 0;
    }
    w->to = 0;
}

/* Is the pose one of turning the board round? */
static s32 _rider_turn_pose(s32 pose) {
    return (u32)(pose - 0x14) < 2 || (u32)(pose - 0x3E) < 2 || pose == 0x16 || pose == 0x40;
}

/* One frame of a rider: jump, move, turn, land or take off, then choose the
   pose and play it. pad and scale go to the function that moves the rider. */
s32 s_comb_80065F5C(u8 *r, s32 pad, s32 scale) {
    S80065F5C state;
    S80065F5C *w = &state;
    s32 half, off, way, n, i, x, z;
    s32 roll, pitch;            /* how the rider leans */
    s32 show_roll, show_pitch;
    s32 was_roll = I16(r, 0x1D8);
#ifdef KEEP_LEAN
    s32 was_pitch = I16(r, 0x1DC);
#endif

    w->fell = 0;
    w->mode = 1;
    w->to = 0;
    w->pose = 0x24;
    w->slot = I16(r, RO(0xC4E));
    w->turn_held = I32(r, 0x720);
    w->edge_held = I32(r, 0x724);
    w->demo = (s8)I8(r, RO(0x491E));
    w->pad = I8(r, RO(0x491F));
    w->voice = I8(*(u8 **)(r + RO(0x4920)), 3);
    w->speed = SPEED;
    w->keys = I32(r, 0x28);
    w->old = I32(r, 0x80);
    w->hit = (w->keys ^ w->old) & w->keys;
#ifdef KEEP_LEAN
    if (AIR == 0 && I16(r, 0x772) != 0 && --I16(r, 0x772) == 0) {
        WAITING = 0;
        I16(r, RO(0x4904)) = 0;
    }
#endif
    I32(r, 0x40) = 0;
    I16(r, RO(0x48C0)) = 0;
    I16(r, RO(0xCB8)) = I16(r, RO(0xCB6));
    I16(r, RO(0x4908)) = RAIL;
    I32(r, 0x73C) = FALL_LEFT;
    I16(r, 0x1D8) = 0;
    I16(r, 0x1DC) = 0;
    s_comb_800966A8((SVECTOR *)(r + 0x1D8));
    w->now = POSE;
    if (w->now >= 0x2C) {
        w->now -= 0x2A;
    }
    w->high = (w->now - 0x26) / 2;
    w->low = w->now - 0x26 - w->high * 2;
    w->grab = CHOOSE_TRICK(r);
    I16(r, 0x7C0) = -(SWITCH != I32(r, RO(0xC58)));

    _rider_jump(r, w);
    STEP_1(r);
    half = I32(LIMITS, 0x40) != 0 ? -(I16(r, 0x7C0) != 0) : 0;
    MOVE(r, AIR, half, (w->keys ^ w->old) & KEY_JUMP, pad, scale);
    if (AIR == 0 && RAIL == 3) {
        n = I16(r, RO(0x490C)) * 0x1000 / 360;
        if ((n < 0 ? -n : n) >= 0x356) { /* too steep to slide along */
            STOP(r, 0);
            RAIL = 0;
            _rider_falls(r, 3, 0);
        }
    }
    COLLIDE(r);
    s_comb_8006A4F8(r, 0);
    if (JUMPING == 2 && (w->keys & KEY_JUMP)) {
        _rider_wind(r, w, KEY_RIGHT, &SPIN, 1);
        _rider_wind(r, w, KEY_LEFT, &SPIN, -1);
        _rider_wind(r, w, KEY_UP, &FLIP, 1);
        _rider_wind(r, w, KEY_DOWN, &FLIP, -1);
    }
    if (FALL_LEFT != 0 || (I16(r, RO(0xC40)) == 0 && w->now == 2) || JUMPING == 2 || TURNING != 0) {
        w->turn_held = 0;
        w->edge_held = 0;
        if (AIR == 0) {
            if (w->keys & KEY_EDGE) {
                n = EDGE(r, I32(LIMITS, 0x34), I32(LIMITS, 0x38));
            } else {
                n = EDGE(r, I32(LIMITS, 0x2C), I32(LIMITS, 0x30));
            }
            if ((SWITCH != 0) == (n != 0)) {
                I16(r, 0x760)--;
            } else {
                I16(r, 0x760) = 0xF;
            }
        }
    } else {
        _rider_turn(r, w);
    }

    /* frames left or right is held */
    n = I16(r, RO(0xC3C));
    if ((w->keys & KEY_LEFT) && n <= 0) {
        n--;
    } else if (w->keys & KEY_RIGHT) {
        n++;
    } else if (n != 0) {
        n += n > 0 ? -1 : 1;
    }
    i = I16(BOARD, 0xC);
    if (i < n) {
        n = i;
    } else if (n < -i) {
        n = -i;
    }
    I16(r, RO(0xC3C)) = n;

    x = I32(r, RO(0x48E8));
    z = I32(r, RO(0x48F0));
    if (SWITCH == 0) {
        x = -x;
        z = -z;
    }
    way = ratan2(x, z);
    off = WRAP(way - YAW);
    if (AIR == 0) {
        if (TURNING == 0 && (w->hit & KEY_JUMP)) {
            JUMPING = 1;
        }
        if ((u32)(off + 0x400) > 0x800) { /* riding backwards */
            if (WAS_AIR == 0) {
                I16(r, 0x760)--;
            } else if (FALL_KIND != 4) {
                SWITCH = SWITCH == 0 ? 0x2A : 0;
                way -= 0x800;
                I16(r, 0x7C0) = ~I16(r, 0x7C0);
            }
        } else {
            I16(r, 0x760) = 0xF;
        }
        if (I16(r, 0x760) <= 0 && I32(LIMITS, 0x28) / 2 < w->speed && PLAY != 3) {
            SWITCH = SWITCH == 0 ? 0x2A : 0;
            PLAY = 1;
        }
        if (WAS_AIR != 0) {
            _rider_lands(r, w, off, way);
        }
        if (I32(r, RO(0x48B8)) != 0 && I32(r, 0x148) == 0) {
            I16(r, RO(0x48C0)) = -1;
        }
        w->slot = 0;
        I32(r, RO(0x810)) = 0;
        I16(r, RO(0xC3E)) = 0;
        LET_GO = 0;
        for (i = 0; i < 2; i++) {
            TRICK(i, 0) = 0;
            TRICK(i, 1) = 0;
            SECOND(i) = 0;
        }
        I16(r, RO(0xCB4)) = YAW;
    } else {
        if (WAS_AIR == 0) {
            _rider_takes_off(r, w);
        }
#ifdef OVL_HP
        else {
            n = I32(r, 0x74) - I32(r, 0x30);
            if (I32(TRACK, 0x28) < n) {
                I32(TRACK, 0x28) = n;
            }
        }
#endif
        if (w->demo < 0 && WAITING != 0) {
            if (I16(r, RO(0x88A)) < I16(r, RO(0x888)) && I32(r, RO(0x850)) != 0) {
                I16(r, RO(0x88A))++;
                I32(r, RO(0x7D8)) = 0;
                I32(r, RO(0x814)) = 0;
            }
            WAITING = 0;
        }
        if (JUMPING != 3) {
            JUMPING = 0;
        }
        if (w->now == 6) {
            SPIN_LEFT = -1;
            FLIP_LEFT = -1;
        }
        I32(r, RO(0x810)) = -1;
        if (RAIL == 0) {
            I16(r, RO(0xC3E))++; /* frames in the air */
        }
    }
    if (FALL_LEFT != 0 || WOBBLE != 0) {
        JUMPING = 0;
        I32(r, 0x754) = 0;
        I32(r, 0x7A4) = 0;
        I32(r, 0x7A8) = 0;
    }

    /* the next pose */
    if (JUMPING == 3 && AIR != 0 && w->grab != 0 && FALL_LEFT == 0 && WOBBLE == 0) {
        JUMPING = AIR == 1 ? 4 : 5;
    }
    switch (JUMPING) {
    case 1:
        w->pose = 4;
        break;
    case 2:
        w->pose = -1;
        break;
    case 3:
        w->pose = 5;
        _rider_spin_pose(r, w);
        w->mode = PLAY;
        break;
    case 0:
    case 4:
    case 5:
        if (FALL_LEFT != 0) {
            _rider_fall_pose(r, w);
        } else if (WOBBLE != 0) {
            _rider_wobble(r, w);
        } else if (AIR != 0) {
            _rider_air_pose(r, w);
        } else {
            _rider_ground_pose(r, w);
        }
        break;
    }
    if (I32(r, 0x73C) == 0 && FALL_LEFT != 0 && HEARD) { /* the fall starts now */
        switch (FALL_KIND) {
        case 0:
            SAY(VOICE_FALL, w->voice);
            Speaker_Say(TUNE_FALL);
            break;
        case 1:
        case 2:
            Speaker_Say(TUNE_DIVE);
            break;
        case 3:
        case 4:
            SAY(VOICE_HIT, w->voice);
            Speaker_Say(TUNE_HIT);
            break;
        }
    }
    if ((u32)w->pose < 2) {
        w->pose = 2;
    }
    n = LEAN(r);
    roll = n >> 16;
    pitch = (s16)n;
    if (AIR == 0 && RAIL == 3) {
        _rider_off_rail(r, w);
    }
    if (TURNING != 0) {
        if (TURNING == 1) {
            w->pose = RAIL != 0 && SWITCH != 0 ? 0x40 : 0x14;
            w->mode = 1;
        } else if (TURNING == 2) {
            w->pose = RAIL != 0 && SWITCH == 0 ? 0x16 : 0x15;
            w->mode = 1;
        } else {
            w->pose = POSE;
            w->mode = 3;
        }
        roll = 0;
        s_comb_8006A874(r);
    }
    if (w->pose == 6) {
        w->mode = 2;
    } else if (w->pose == 0x24) {
        w->pose = 0x24 + (I32(LIMITS, 0x24) < w->speed);
        w->mode = 2;
    }
    if ((u32)(w->pose - 0x26) >= 4 && (u32)(RAIL - 1) >= 2) {
        w->to = 0;
    }
    if ((u32)(w->pose - 2) < 0x2A && !(w->mode == 3 && w->pose == 0x16)) {
        w->pose += SWITCH;
    }
    if (JUMPING == 0 && AIR == 0 && RAIL == 3 && FALL_LEFT == 0 && WOBBLE == 0) {
        _rider_rail_pose(r, w);
    }
    s_comb_80065968(ANIM, w->pose, w->mode, w->to);
    if (w->pose != -1 && w->mode != 0) {
        POSE = w->pose;
    }

#ifdef KEEP_LEAN
    if (AIR != 0) {
        roll = was_roll;
        pitch = was_pitch;
    }
    show_roll = roll;
    show_pitch = pitch;
    I16(r, 0x1D8) = roll;
    I16(r, 0x1DC) = pitch;
#else
    show_roll = was_roll;
    show_pitch = 0;
    if (AIR == 0) {
        show_roll = roll;
        show_pitch = pitch;
        if (RAIL == 3) {
            show_roll = I16(r, RO(0x490C)) * 0x1000 / 360;
            if (I16(r, RO(0x490E)) == 0) {
                show_roll = -show_roll;
            }
        }
    }
    I16(r, 0x1D8) = (s16)show_roll / 2;
    I16(r, 0x1DC) = (s16)show_pitch / 2;
#endif
    DRAW_LEAN(r);
    I16(r, 0x1D8) = show_roll;
    I16(r, 0x1DC) = show_pitch;

    /* the board is being turned round: is it done? */
    if (TURNING != 0 && _rider_turn_pose(w->pose)) {
        if (FRAMES_LEFT == -1) {
            half = (u32)(TURNING - 1) < 2;
            if (half || w->pose == 0x16 || w->pose == 0x40) {
                SWITCH = SWITCH == 0 ? 0x2A : 0;
                if (half) {
                    YAW = WRAP(YAW + 0x800);
                }
                if (AIR != 0) {
                    I16(r, RO(0xCB4)) = YAW;
                }
            }
            TURNING = 0;
            RAIL = 0;
        } else if ((u32)(RAIL - 1) < 2 && PLAY == 1 && FRAME == 7) {
            n = TURNING;
            if (w->pose == 0x14 || w->pose == 0x3F) {
                n = 0x400;
            } else if (w->pose == 0x16 || w->pose == 0x40) {
                n = -0x400;
            }
            RAIL = 3;
            TURNING = 0;
            I16(r, RO(0x4910)) = 0;
            YAW = WRAP(I16(r, RO(0x490A)) + n);
        }
    } else {
        TURNING = 0;
    }

    if (AIR == 0 && FRAMES_LEFT == -1 && FALL_LEFT != 0) {
        if (FALL_KIND != 3 || FALL_LEFT < 2 || SPEED < 0x3983) {
            FALL_LEFT--;
        }
    }
    switch (JUMPING) {
    case 1:
        if (FRAMES_LEFT == -1) {
            JUMPING = 2;
            I32(r, 0x754) = 1;
        } else if ((w->old ^ w->keys) & w->old & KEY_JUMP) {
            JUMPING = 4;
        }
        break;
    case 3:
        if (FRAMES_LEFT == -1 && TURNING == 0) {
            if (PLAY != 1 || w->now == 5) {
                JUMPING = 5;
            } else {
                if (SPIN_LEFT > 0) {
                    SPIN_LEFT--;
                }
                if (FLIP_LEFT > 0) {
                    FLIP_LEFT--;
                }
                if (SPIN_LEFT <= 0 && FLIP_LEFT <= 0) {
                    PLAY = 3;
                }
            }
        }
        break;
    }
    if ((w->keys & KEY_10) && (w->keys & KEY_15)) {
        sd_comb_800A5AE4 = 0;
        sd_comb_800A5D40 = 0;
        sd_comb_800A5DA0 = 0;
    }
    I32(r, 0x20) = roll;
    I32(r, 0x24) = pitch;
    s_comb_80060BD8(*(s16 **)(r + 0x6D8), r + 0x2C);
    I16(r, RO(0xC4E)) = w->slot;
    I32(r, 0x720) = w->turn_held;
    I32(r, 0x724) = w->edge_held;
    if (I16(r, 0x762) != 0) {
        I16(r, 0x762)--;
    }
#if !defined(OVL_HP) && !defined(OVL_VS)
    s_comb_8007A218(*(u8 **)(r + RO(0x4914)), I32(r, 0x2C) - I32(r, 0x84), I32(r, 0x30) - I32(r, 0x88),
                    I32(r, 0x34) - I32(r, 0x8C), AIR <= 0 || AIR >= 3);
#endif
    I32(r, RO(0xCC0))++;
#ifdef OVL_TM
    I32(r, RO(0xCBC))++;
#else
    n = I32(r, RO(0xCBC));
    if (n < 0x1D4C) { /* the recording of the buttons */
        I32(r, RO(0xCBC)) = n + 1;
        I16(r, RO(0xE20) + n * 2) = w->keys;
    }
#endif
    /* buttons, place and so on of the last two frames */
    *(S80065F5C_H *)(r + 0xD8) = *(S80065F5C_H *)(r + 0x80);
    *(S80065F5C_H *)(r + 0x80) = *(S80065F5C_H *)(r + 0x28);
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80065F5C);
#endif
#undef I8
#undef I16
#undef I32
#undef CHOOSE_TRICK
#undef PUSH
#undef JUMP
#undef STEP_1
#undef MOVE
#undef STOP
#undef COLLIDE
#undef EDGE
#undef POINTS
#undef LEAN
#undef COMBOS
#undef KEEP_LEAN
#undef DRAW_LEAN
#undef SAY
#undef VOICE
#undef VOICE_SIT
#undef TUNE_FALL
#undef TUNE_DIVE
#undef TUNE_HIT
#undef TUNE_POINTS
#undef VOICE_HIT
#undef VOICE_COMBO
#undef VOICE_FALL
#undef KEY_UP
#undef KEY_DOWN
#undef KEY_LEFT
#undef KEY_RIGHT
#undef KEY_JUMP
#undef KEY_EDGE
#undef KEY_10
#undef KEY_TURN_R
#undef KEY_TURN_L
#undef KEY_15
#undef AIR
#undef WAS_AIR
#undef YAW
#undef JUMPING
#undef ANIM
#undef FRAMES_LEFT
#undef POSE
#undef FRAME
#undef PLAY
#undef LIMITS
#undef FALL_KIND
#undef FALL_LEFT
#undef WOBBLE
#undef FLIP
#undef SPIN
#undef FLIP_LEFT
#undef SPIN_LEFT
#undef TRACK
#undef WAITING
#undef BOARD
#undef TRICK
#undef SECOND
#undef LET_GO
#undef JUST
#undef SWITCH
#undef TILT
#undef SPEED
#undef RAIL
#undef TURNING
#undef WRAP
#undef HEARD
