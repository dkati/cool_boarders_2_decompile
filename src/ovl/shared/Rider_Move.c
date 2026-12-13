/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#define I8(p, o) (*((u8 *)(p) + (o)))
#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
/* what differs between the overlays */
#if OVL_RIDER == 0
#define CHOOSE_TRICK Trick_ReadButtons
#define PUSH Rider_PushCopy
#define JUMP Rider_JumpUp
#define STEP_1 Rider_AddGravity
#define MOVE Rider_LimitSpeed
#define STOP Rider_Push
#define COLLIDE Rider_Grind
#define EDGE Rider_TurnSpeed
#define POINTS Trick_CountPoints
#define LEAN Rider_GetSlope
#define COMBOS g_GrabPairs
#else
#define CHOOSE_TRICK Trick_ReadButtons2
#define PUSH Rider_PushCopy2
#define JUMP Rider_JumpUp2
#define STEP_1 Rider_AddGravity2
#define MOVE Rider_LimitSpeed2
#define STOP Rider_Push2
#define COLLIDE Rider_Grind2
#define EDGE Rider_TurnSpeed2
#define POINTS Trick_CountPoints2
#define LEAN Rider_GetSlope2
#define COMBOS g_GrabPairs2
#endif
#if defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_SBC1)
#define KEEP_LEAN   /* the lean is used whole, and kept in the air */
#define DRAW_LEAN Rider_SetMatricesTilted
#elif OVL_RIDER == 0
#define DRAW_LEAN Rider_SetMatrices
#else
#define DRAW_LEAN Rider_SetMatrices2
#endif
#if OVL_RIDER == 0 || defined(OVL_BP) || defined(OVL_HP)
#define SAY Rider_Cry
#else
#define SAY Rider_Cry2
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
extern void Rider_WindSpins();
extern s16 Board_SetSpeeds();
extern void Figure_Play();
extern void Camera_ClearSlopes();
extern void Camera_AddPoint();
extern void SoundQueue_AddEffect();
extern int rand();
extern long SquareRoot0();
extern s16 COMBOS[];            /* pairs of tricks that go together, 0 ends */
extern s16 sd_comb_8009A5EC[];  /* 3 voices for a jump with a spin */
extern s32 g_EdgeTurnStep;    /* turning per frame held: edge, plain */
extern s32 g_TurnStep;
extern s32 g_RaceFlags;
extern s32 sd_comb_800A5D40;
extern s32 sd_comb_800A5DA0;
#if !defined(OVL_HP) && !defined(OVL_VS)
extern void SnowSpray_Add();
#endif
#ifdef OVL_HP
extern s16 g_PipeWall;          /* which wall of the pipe */
extern u16 g_PipeJumps;
extern u8 g_JudgedJump[], g_JudgedRun[];
extern void Trick_SayName();
extern void Judges_AddJump();
extern void Sound_PlayEffect();
extern void Speech_Say();
extern long SquareRoot12();
#endif
#ifdef OVL_TM
extern s32 Park_CheckTrick();
extern void Trick_KeepLast();
extern u32 TimeLimit_Change(u32 n, s32 mode);
#endif
/* what each button does: masks set by the options */
extern u16 g_Buttons[16];
#define KEY_UP g_Buttons[0]
#define KEY_DOWN g_Buttons[1]
#define KEY_LEFT g_Buttons[2]
#define KEY_RIGHT g_Buttons[3]
#define KEY_JUMP g_Buttons[5]
#define KEY_EDGE g_Buttons[6]
#define KEY_10 g_Buttons[10]
#define KEY_TURN_R g_Buttons[11]
#define KEY_TURN_L g_Buttons[13]
#define KEY_15 g_Buttons[15]

/* parts of the rider */
#define AIR I16(r, RIDER_AIR)        /* 0 = on the ground */
#define WAS_AIR I16(r, RIDER_LAST_AIR)    /* the same, one frame ago */
#define YAW I16(r, RIDER_YAW)
#define JUMPING I16(r, RIDER_JUMPING)    /* 1 = crouching, 2 = ready, 3 and 4 = off, 5 = trick */
#define ANIM (r + RIDER_FIGURE)
#define FRAMES_LEFT I32(r, RIDER_FRAMES_LEFT) /* ANIM + 0x4DC, -1 = it is over */
#define POSE I32(r, RIDER_POSE)
#define FRAME I32(r, RIDER_FRAME)
#define PLAY I32(r, RIDER_PLAY)
#define LIMITS (r + RIDER_BOARD)
#define FALL_KIND I32(r, RIDER_FALL_KIND)
#define FALL_LEFT I32(r, RIDER_FALL)
#define WOBBLE I16(r, RIDER_WOBBLE)    /* frames left before a dive, its sign the side */
#define FLIP I32(r, RIDER_FLIP)
#define SPIN I32(r, RIDER_SPIN)
#define FLIP_LEFT I16(r, RIDER_FLIP_LEFT)
#define SPIN_LEFT I16(r, RIDER_SPIN_LEFT)
#define TRACK (r + RIDER_JUMP)   /* the jump being made */
#define WAITING I32(r, RIDER_IN_JUMP)
#define BOARD (*(u8 **)(r + RIDER_SKILLS))
#define TRICK(slot, i) I16(r, RIDER_TRICKS + (slot) * 4 + (i) * 2)
#define SECOND(slot) I16(r, RIDER_TRICK_PART + (slot) * 2)
#define LET_GO I16(r, RIDER_LET_GO)
#define JUST I16(r, RIDER_TRICK_NEW)
#define SWITCH I16(r, RIDER_SWITCH) /* 0 or 0x2A: added to the pose */
#define TILT I16(r, RIDER_TILT)
#define SPEED I32(r, RIDER_SPEED)
#define RAIL I16(r, RIDER_RAIL) /* 3 = sliding along something, 1 and 2 = turning off it */
#define TURNING I16(r, RIDER_TURNING)
#define WRAP(a) ((s32)((u32)(a) << 20) >> 20)
/* heard: the rider of a person, and not in a replay */
#define HEARD (w->demo == 0 && w->pad != 0)


#ifdef NON_MATCHING
typedef struct { s32 w[13]; } S80065F5C_T;
typedef struct { s32 w[22]; } S80065F5C_H;
/* what the parts of Rider_Move share */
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

/* The rider falls: kind 1 to 3 (RIDER_FALL), what 0 to 4 (RIDER_FALL_KIND). */
static void _rider_falls(u8 *r, s32 kind, s32 what) {
    s32 pad;

    if (FALL_LEFT == 0) {
        FALL_LEFT = kind;
        FALL_KIND = what;
        I32(r, RIDER_FALL_SPEED) = SPEED;
        if (I16(r, RIDER_COUNT_FALLS) != 0 && **(s16 **)(r + RIDER_CAMERA) != 3) {
            I16(r, RIDER_FALLS)++;
        }
    }
    pad = I8(r, RIDER_SOUND);
    if (pad != 0) {
        SoundQueue_AddEffect(7, pad);
    }
}

/* 35 % of the speed is left, along the direction of movement */
static void _rider_slows(u8 *r, s32 way) {
    YAW = way;
    I32(r, RIDER_VELOCITY) = I32(r, RIDER_VELOCITY) * 0x23 / 100;
    I32(r, RIDER_VELOCITY + 0x4) = I32(r, RIDER_VELOCITY + 0x4) * 0x23 / 100;
    I32(r, RIDER_VELOCITY + 0x8) = I32(r, RIDER_VELOCITY + 0x8) * 0x23 / 100;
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
    s32 way = I16(r, RIDER_SIDE_HELD);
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
    s32 no_push = -(I16(r, RIDER_ZONE) == 0x1E);
#endif
    s32 n;

    if (!(w->keys & KEY_EDGE) && (u32)(JUMPING - 1) >= 2) {
        if (AIR == 0) {
            n = I32(r, RIDER_LEAN); /* leaning forward > 0, back < 0 */
            if (w->keys & KEY_UP) {
                I32(r, RIDER_LEAN) = n >= 0 ? n + 1 : 1;
            } else if (w->keys & KEY_DOWN) {
                I32(r, RIDER_LEAN) = n <= 0 ? n - 1 : -1;
            } else {
                I32(r, RIDER_LEAN) = 0;
            }
        }
    } else {
        I32(r, RIDER_LEAN) = 0;
    }
    if (JUMPING == 2 && I32(r, RIDER_CROUCHED) != 0 && !(w->keys & KEY_JUMP)) {
        JUMPING = 3;
        I16(r, 0x1C) = 0;
    }
    switch (JUMPING) {
    case 2:
        if (I32(r, RIDER_CROUCHED) == 0) {
            JUMPING = 0;
        } else {
            I32(r, RIDER_CROUCHED)++; /* the button is still held, see above */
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
        turn = _rider_steer(r, w, &w->edge_held, g_EdgeTurnStep, 1);
    } else {
        if ((w->edge_held > 0 && (w->keys & KEY_RIGHT)) || (w->edge_held < 0 && (w->keys & KEY_LEFT))) {
            w->to = 6;
        }
        w->edge_held = 0;
        turn = _rider_steer(r, w, &w->turn_held, g_TurnStep, 0);
    }
    if (AIR == 0) {
        n = I32(r, RIDER_LEAN_SIDE);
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
        if (I32(r, RIDER_LEAN) < 0) {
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
        I32(r, RIDER_SPIN_ANGLE) += turn;
        I32(r, RIDER_HALF_TURNS) = (I32(r, RIDER_SPIN_ANGLE) + 0x200) >> 11; /* half turns */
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
            v = I32(r, RIDER_FLIP_ANGLE);
            v = SWITCH != 0 ? v - n : v + n;
            I32(r, RIDER_FLIP_ANGLE) = v;
            I32(r, RIDER_FLIPS) = v >= 0 ? (v + 0x400) >> 12 : -((0x400 - v) >> 12); /* full flips */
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
        I32(r, RIDER_JUMP_RESULT) = -1;
    } else if (I8(t, TRICK_GRABS) != 0 || I16(t, TRICK_SPIN) != 0 || I16(t, TRICK_FLIP) != 0) {
        n = I32(t, TRICK_TOTAL);
#ifdef OVL_HP
        tune = n < 0x1F4 ? 0x23 : n < 0x258 ? 0x24 : n < 0x2BC ? 0x25 : n < 0x320 ? 0x26
             : n < 0x384 ? 0x27 : n < 0x3E8 ? 0x28 : 0x29;
#elif defined(TUNE_POINTS)
        tune = TUNE_POINTS + (n < 0x258 ? 0 : n < 0x2BC ? 1 : n < 0x320 ? 2 : n < 0x384 ? 3 : 4);
#endif
        I32(r, RIDER_JUMP_RESULT) = 1;
    } else {
#ifdef TUNE_POINTS
        tune = TUNE_POINTS + 5;
#endif
        I32(r, RIDER_JUMP_RESULT) = 0;
        I32(t, TRICK_TOTAL) = 0;
        I16(t, TRICK_MADE) = 0;
    }
#ifdef OVL_HP
    if (I16(t, TRICK_MADE) == -1 && HEARD) {
        Trick_SayName(t);
        if (I32(t, TRICK_TOTAL) >= 0x384) {
            Sound_PlayEffect(0x1A, w->pad);
        }
    }
    Judges_AddJump(g_JudgedJump, g_JudgedRun);
    g_PipeJumps++;
    if (tune >= 0 && w->demo == 0) {
        Speech_Say(tune);
    }
#else
#ifdef OVL_TM
    if (Park_CheckTrick(sd_comb_800A5D0C[0], t, w->pad) == -1) {
        TimeLimit_Change(0x2710, 1);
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
    n = I16(r, RIDER_TRICK_COUNT);
    list = *(u8 **)(r + RIDER_TRICK_LIST);
    if (n < I16(r, RIDER_TRICK_MAX) && list != 0) {
        if (w->demo >= 0) {
            ((S80065F5C_T *)list)[n] = *(S80065F5C_T *)t;
            I16(r, RIDER_BONUS) += I32(t, TRICK_TOTAL);
        }
        I16(r, RIDER_TRICK_COUNT)++;
        I32(r, RIDER_JUMP_POINTS) = 0;
        I32(r, RIDER_TRICK_NAME) = 0;
#ifdef OVL_TM
        Trick_KeepLast(r);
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
    if (g_PipeWall == 1) {
        n = -n;
    }
    if (n < 0) {
        n += 0x800;
    }
    i = I32(r, RIDER_VELOCITY + 0x8);
    i = i != 0 ? ratan2(I32(r, RIDER_VELOCITY + 0x4), -i) : 0x400;
    I32(TRACK, TRICK_FROM_Z) = WRAP(n - i);
#endif
    if (PLAY != 3 && (u32)(w->now - 0x17) < 0xD) { /* still holding a trick */
        YAW = way;
        I32(r, RIDER_ARROW_LEFT) = 0x3C;
        if (w->fell == 0) {
            _rider_falls(r, 3, 0);
            w->fell = -1;
        }
    }
    if (I16(r, RIDER_AIR_FRAMES) >= 0x1F && I32(LIMITS, 0x28) < SPEED) {
        n = off < 0 ? -off : off;
        if (n > 0x400) {
            n = 0x800 - n;
        }
        if (n + I16(BOARD, 8) >= I32(LIMITS, 0x3C)) { /* too far across */
            I32(r, RIDER_ARROW_LEFT) = 0x3C;
            if (w->fell == 0) {
                _rider_falls(r, 3, 0);
                w->fell = -1;
            }
            _rider_slows(r, way);
        }
        I16(r, RIDER_SOFT_LANDING) = 0;
    } else {
        I16(r, RIDER_SOFT_LANDING) = -1;
    }
    if (WOBBLE != 0 || (u16)(TILT + 0x400) > 0x800) { /* upside down */
        I32(r, RIDER_ARROW_LEFT) = 0x3C;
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
    I16(TRACK, TRICK_LIP) = g_PipeWall;
#endif
    I32(TRACK, TRICK_TOTAL) = POINTS(r, TRACK);
    if (WAITING != 0) {
        _rider_scores(r, w);
    }
    I16(r, 0x7C2) = 0;
    I32(r, RIDER_CROUCHED) = 0;
    SPIN = 0;
    FLIP = 0;
    TILT = 0;
    I32(r, RIDER_SPIN_ANGLE) = 0;
    I32(r, RIDER_FLIP_ANGLE) = 0;
    JUMPING = 0;
    SPIN_LEFT = -1;
    FLIP_LEFT = -1;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            I16(r, 0x77E + i * 0x18 + j * 0xC) = 0;
        }
    }
    I16(r, RIDER_SLIDING) = 0;
    if (WAS_AIR == 2) {
        I32(*(u8 **)(r + RIDER_CAMERA), 0x190) = 0x1E;
    }
    I16(r, RIDER_SNOW_NOW) = Board_SetSpeeds(LIMITS, I16(r, RIDER_SNOW));
    n = I16(r, RIDER_AIR_FRAMES) * 4 + 0x30;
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
    I32(r, RIDER_HALF_TURNS) = 0;
    I32(r, RIDER_FLIPS) = 0;
    I32(r, RIDER_TRICK_HELD) = 0;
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
    I8(t, TRICK_GRABS) = 0;
    I8(t, TRICK_GRABS + 1) = 0;
    I8(t, TRICK_HOLD) = 0;
    I8(t, TRICK_LANDING) = 0;
    I8(t, TRICK_BACKSIDE) = 0;
    I8(t, TRICK_ALLEYOOP) = 0;
    I8(t, TRICK_TO_FAKIE) = 0;
    I16(t, TRICK_SPIN) = 0;
    I16(t, TRICK_FLIP) = 0;
    I16(t, TRICK_BOTH) = 0;
    I16(t, TRICK_LENGTH) = 0;
    I32(t, TRICK_TOTAL) = 0;
    I16(t, TRICK_GRAB1) = -1;
    I16(t, TRICK_GRAB2) = -1;
    I16(t, TRICK_HALF_TURNS) = 0;
    I16(t, TRICK_FLIPS) = 0;
    I16(t, TRICK_LIP) = 0;
    I16(t, TRICK_WOUND_UP) = spins;
    I16(t, TRICK_MADE) = -1;
#ifdef OVL_HP
    I32(t, TRICK_TAKEOFF) = SquareRoot12((w->speed >> 6) * (w->speed >> 6)
                                + (I32(r, RIDER_VELOCITY + 0x4) >> 6) * (I32(r, RIDER_VELOCITY + 0x4) >> 6));
    I32(t, TRICK_FROM_X) = 0; /* height */
    I32(t, TRICK_FROM_Z) = 0;
#else
    I32(t, TRICK_TAKEOFF) = w->speed;
    I32(t, TRICK_FROM_X) = I32(r, RIDER_POS);
    I32(t, TRICK_FROM_Z) = I32(r, 0x34);
#endif
    I8(t, TRICK_FAKIE) = SWITCH != I32(r, RIDER_START_SWITCH) ? 0x28 : 0;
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
    I32(r, RIDER_CROUCHED) = 0;
    SPIN = 0;
    FLIP = 0;
    WOBBLE = 0;
    I16(r, RIDER_WOBBLE_FROM) = 0;
}

/* Losing balance: the other direction saves the rider, else it is a dive. */
static void _rider_wobble(u8 *r, S80065F5C *w) {
    s32 n = WOBBLE;
    s32 right = n > 0;

    if (w->hit & (right ? KEY_LEFT : KEY_RIGHT)) {
        WOBBLE = 0;
        I16(r, RIDER_WOBBLE_FROM) = 0;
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
    I32(r, RIDER_ARROW_LEFT) = 0x3C;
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
            I32(r, RIDER_TRICK_HELD)++;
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
            I32(r, RIDER_TRICK_HELD) = 0;
        } else if (slot == 0 && TRICK(1, 0) != 0) {
            w->slot = slot = 1;
            SECOND(0) = 0;
            I32(r, RIDER_TRICK_HELD) = 0;
        } else if (w->grab != TRICK(slot, part)) {
            LET_GO = 1;
        }
    }
    if (LET_GO == 0 && FRAMES_LEFT < 0) {
        I32(r, RIDER_TRICK_HELD)++; /* frames it is held */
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
    if (w->now != 2 || I16(r, RIDER_SOFT_LANDING) != 0) {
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
    lean = I32(r, RIDER_LEAN);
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
    s32 side = I16(r, RIDER_RAIL_SIDE), off = 0, yaw;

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
            Figure_Play(ANIM, 0x16, 1, I32(ANIM, 0x20C));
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
            Figure_Play(ANIM, 0x40, 1, I32(ANIM, 0x2B4));
            POSE = 0x40;
            TURNING = 3;
        }
        RAIL = 2;
    }
    if (off) {
        yaw = I16(r, RIDER_RAIL_YAW);
        if ((side == 0) == (SWITCH == 0)) {
            yaw += 0x800;
        }
        YAW = WRAP(yaw);
    }
}

/* The pose while sliding along a rail. */
static void _rider_rail_pose(u8 *r, S80065F5C *w) {
    s32 side = I16(r, RIDER_RAIL_SIDE), tilt = I16(r, RIDER_RAIL_TILT);

    if (side == 0) {
        SWITCH = tilt >= 0 ? 0x2A : 0;
        w->pose = tilt >= 0 ? 0x56 : 0x57;
    } else {
        SWITCH = tilt >= 0 ? 0 : 0x2A;
        w->pose = tilt >= 0 ? 0x58 : 0x59;
    }
    if ((w->keys & (tilt >= 0 ? KEY_LEFT : KEY_RIGHT)) || I16(r, RIDER_RAIL_POSE) == 0) {
        if ((PLAY == 3 && FRAMES_LEFT > 0) || (PLAY == 1 && FRAMES_LEFT < 0)) {
            w->mode = 3;
        } else {
            w->mode = 1;
            I16(r, RIDER_RAIL_POSE) = -1;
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
s32 Rider_Move(u8 *r, s32 pad, s32 scale) {
    S80065F5C state;
    S80065F5C *w = &state;
    s32 half, off, way, n, i, x, z;
    s32 roll, pitch;            /* how the rider leans */
    s32 show_roll, show_pitch;
    s32 was_roll = I16(r, RIDER_ROLL);
#ifdef KEEP_LEAN
    s32 was_pitch = I16(r, RIDER_PITCH);
#endif

    w->fell = 0;
    w->mode = 1;
    w->to = 0;
    w->pose = 0x24;
    w->slot = I16(r, RIDER_TRICK_NOW);
    w->turn_held = I32(r, RIDER_TURN_HELD);
    w->edge_held = I32(r, RIDER_EDGE_HELD);
    w->demo = (s8)I8(r, RIDER_WHO);
    w->pad = I8(r, RIDER_SOUND);
    w->voice = I8(*(u8 **)(r + RIDER_START), 3);
    w->speed = SPEED;
    w->keys = I32(r, RIDER_KEYS);
    w->old = I32(r, RIDER_LAST);
    w->hit = (w->keys ^ w->old) & w->keys;
#ifdef KEEP_LEAN
    if (AIR == 0 && I16(r, RIDER_SLIDE_WAIT) != 0 && --I16(r, RIDER_SLIDE_WAIT) == 0) {
        WAITING = 0;
        I16(r, RIDER_SLIDING) = 0;
    }
#endif
    I32(r, 0x40) = 0;
    I16(r, RIDER_GONE) = 0;
    I16(r, RIDER_LAST_CHECKPOINT) = I16(r, RIDER_CHECKPOINT);
    I16(r, RIDER_LAST_RAIL) = RAIL;
    I32(r, RIDER_LAST_FALL) = FALL_LEFT;
    I16(r, RIDER_ROLL) = 0;
    I16(r, RIDER_PITCH) = 0;
    s_comb_800966A8((SVECTOR *)(r + RIDER_ROLL));
    w->now = POSE;
    if (w->now >= 0x2C) {
        w->now -= 0x2A;
    }
    w->high = (w->now - 0x26) / 2;
    w->low = w->now - 0x26 - w->high * 2;
    w->grab = CHOOSE_TRICK(r);
    I16(r, RIDER_FAKIE) = -(SWITCH != I32(r, RIDER_START_SWITCH));

    _rider_jump(r, w);
    STEP_1(r);
    half = I32(LIMITS, 0x40) != 0 ? -(I16(r, RIDER_FAKIE) != 0) : 0;
    MOVE(r, AIR, half, (w->keys ^ w->old) & KEY_JUMP, pad, scale);
    if (AIR == 0 && RAIL == 3) {
        n = I16(r, RIDER_RAIL_TILT) * 0x1000 / 360;
        if ((n < 0 ? -n : n) >= 0x356) { /* too steep to slide along */
            STOP(r, 0);
            RAIL = 0;
            _rider_falls(r, 3, 0);
        }
    }
    COLLIDE(r);
    Rider_WindSpins(r, 0);
    if (JUMPING == 2 && (w->keys & KEY_JUMP)) {
        _rider_wind(r, w, KEY_RIGHT, &SPIN, 1);
        _rider_wind(r, w, KEY_LEFT, &SPIN, -1);
        _rider_wind(r, w, KEY_UP, &FLIP, 1);
        _rider_wind(r, w, KEY_DOWN, &FLIP, -1);
    }
    if (FALL_LEFT != 0 || (I16(r, RIDER_SOFT_LANDING) == 0 && w->now == 2) || JUMPING == 2 || TURNING != 0) {
        w->turn_held = 0;
        w->edge_held = 0;
        if (AIR == 0) {
            if (w->keys & KEY_EDGE) {
                n = EDGE(r, I32(LIMITS, 0x34), I32(LIMITS, 0x38));
            } else {
                n = EDGE(r, I32(LIMITS, 0x2C), I32(LIMITS, 0x30));
            }
            if ((SWITCH != 0) == (n != 0)) {
                I16(r, RIDER_BACKWARDS)--;
            } else {
                I16(r, RIDER_BACKWARDS) = 0xF;
            }
        }
    } else {
        _rider_turn(r, w);
    }

    /* frames left or right is held */
    n = I16(r, RIDER_SIDE_HELD);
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
    I16(r, RIDER_SIDE_HELD) = n;

    x = I32(r, RIDER_VELOCITY);
    z = I32(r, RIDER_VELOCITY + 0x8);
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
                I16(r, RIDER_BACKWARDS)--;
            } else if (FALL_KIND != 4) {
                SWITCH = SWITCH == 0 ? 0x2A : 0;
                way -= 0x800;
                I16(r, RIDER_FAKIE) = ~I16(r, RIDER_FAKIE);
            }
        } else {
            I16(r, RIDER_BACKWARDS) = 0xF;
        }
        if (I16(r, RIDER_BACKWARDS) <= 0 && I32(LIMITS, 0x28) / 2 < w->speed && PLAY != 3) {
            SWITCH = SWITCH == 0 ? 0x2A : 0;
            PLAY = 1;
        }
        if (WAS_AIR != 0) {
            _rider_lands(r, w, off, way);
        }
        if (I32(r, RIDER_OUTSIDE) != 0 && I32(r, 0x148) == 0) {
            I16(r, RIDER_GONE) = -1;
        }
        w->slot = 0;
        I32(r, RIDER_TURNS_LEAVE) = 0;
        I16(r, RIDER_AIR_FRAMES) = 0;
        LET_GO = 0;
        for (i = 0; i < 2; i++) {
            TRICK(i, 0) = 0;
            TRICK(i, 1) = 0;
            SECOND(i) = 0;
        }
        I16(r, RIDER_TILT + 0x4) = YAW;
    } else {
        if (WAS_AIR == 0) {
            _rider_takes_off(r, w);
        }
#ifdef OVL_HP
        else {
            n = I32(r, 0x74) - I32(r, 0x30);
            if (I32(TRACK, TRICK_FROM_X) < n) {
                I32(TRACK, TRICK_FROM_X) = n;
            }
        }
#endif
        if (w->demo < 0 && WAITING != 0) {
            if (I16(r, RIDER_TRICK_COUNT) < I16(r, RIDER_TRICK_MAX) && I32(r, RIDER_TRICK_LIST) != 0) {
                I16(r, RIDER_TRICK_COUNT)++;
                I32(r, RIDER_JUMP_POINTS) = 0;
                I32(r, RIDER_TRICK_NAME) = 0;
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
        I32(r, RIDER_TURNS_LEAVE) = -1;
        if (RAIL == 0) {
            I16(r, RIDER_AIR_FRAMES)++; /* frames in the air */
        }
    }
    if (FALL_LEFT != 0 || WOBBLE != 0) {
        JUMPING = 0;
        I32(r, RIDER_CROUCHED) = 0;
        I32(r, RIDER_SPIN_ANGLE) = 0;
        I32(r, RIDER_FLIP_ANGLE) = 0;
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
    if (I32(r, RIDER_LAST_FALL) == 0 && FALL_LEFT != 0 && HEARD) { /* the fall starts now */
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
        Camera_ClearSlopes(r);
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
    Figure_Play(ANIM, w->pose, w->mode, w->to);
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
    I16(r, RIDER_ROLL) = roll;
    I16(r, RIDER_PITCH) = pitch;
#else
    show_roll = was_roll;
    show_pitch = 0;
    if (AIR == 0) {
        show_roll = roll;
        show_pitch = pitch;
        if (RAIL == 3) {
            show_roll = I16(r, RIDER_RAIL_TILT) * 0x1000 / 360;
            if (I16(r, RIDER_RAIL_SIDE) == 0) {
                show_roll = -show_roll;
            }
        }
    }
    I16(r, RIDER_ROLL) = (s16)show_roll / 2;
    I16(r, RIDER_PITCH) = (s16)show_pitch / 2;
#endif
    DRAW_LEAN(r);
    I16(r, RIDER_ROLL) = show_roll;
    I16(r, RIDER_PITCH) = show_pitch;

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
                    I16(r, RIDER_TILT + 0x4) = YAW;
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
            I16(r, RIDER_RAIL_POSE) = 0;
            YAW = WRAP(I16(r, RIDER_RAIL_YAW) + n);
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
            I32(r, RIDER_CROUCHED) = 1;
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
        g_RaceFlags = 0;
        sd_comb_800A5D40 = 0;
        sd_comb_800A5DA0 = 0;
    }
    I32(r, 0x20) = roll;
    I32(r, RIDER_LEAN_SIDE) = pitch;
    Camera_AddPoint(*(s16 **)(r + RIDER_CAMERA), r + RIDER_POS);
    I16(r, RIDER_TRICK_NOW) = w->slot;
    I32(r, RIDER_TURN_HELD) = w->turn_held;
    I32(r, RIDER_EDGE_HELD) = w->edge_held;
    if (I16(r, RIDER_POST_WAIT) != 0) {
        I16(r, RIDER_POST_WAIT)--;
    }
#if !defined(OVL_HP) && !defined(OVL_VS)
    SnowSpray_Add(*(u8 **)(r + RIDER_SPRAY), I32(r, RIDER_POS) - I32(r, RIDER_LAST_POS), I32(r, 0x30) - I32(r, 0x88),
                    I32(r, 0x34) - I32(r, 0x8C), AIR <= 0 || AIR >= 3);
#endif
    I32(r, RIDER_FRAMES)++;
#ifdef OVL_TM
    I32(r, RIDER_TIME)++;
#else
    n = I32(r, RIDER_TIME);
    if (n < 0x1D4C) { /* the recording of the buttons */
        I32(r, RIDER_TIME) = n + 1;
        I16(r, RIDER_RECORD_KEYS + n * 2) = w->keys;
    }
#endif
    /* buttons, place and so on of the last two frames */
    *(S80065F5C_H *)(r + RIDER_LAST2) = *(S80065F5C_H *)(r + RIDER_LAST);
    *(S80065F5C_H *)(r + RIDER_LAST) = *(S80065F5C_H *)(r + RIDER_KEYS);
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Move);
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
