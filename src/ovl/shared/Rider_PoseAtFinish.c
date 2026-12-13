/* for: bp free hp omt sbc1 sbc2 tm */
/* What is different in each overlay. The voice lines are numbers of
   Rider_Cry, the tunes of Speaker_Say. */
#if defined(OVL_HP) || defined(OVL_FREE)
#define POSE Rider_SetPose
#else
#define POSE Rider_SetPose2
#endif
#if defined(OVL_FREE) || defined(OVL_SBC2)
#define SPEEDS(mode) Race_MeasureSpeeds(mode, -1)
extern void Race_MeasureSpeeds();
#else
#define SPEEDS(mode) Race_MeasureSpeeds2(mode, 0)
extern void Race_MeasureSpeeds2();
#endif
#ifdef OVL_FREE
#define BOARD_SOUND Rider_UpdateBoardSound
#else
#define BOARD_SOUND Rider_UpdateBoardSound2
#endif
#if defined(OVL_HP) || defined(OVL_FREE)
#define CRY Rider_Cry
#else
#define CRY Rider_Cry2
#endif
#if defined(OVL_BP) || defined(OVL_HP) || defined(OVL_TM)
#define STAGES /* he rides on, then come the results, then he poses */
#endif
extern void POSE();
extern void BOARD_SOUND();
extern void CRY();
extern void Race_StartFrame();
extern void Race_DrawFrame();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern s32 Rider_Move();
extern void BoardSound_Stop();
extern void Speaker_Say();
extern void Sound_PlayEffectOn();
extern void Sound_SetVoiceVolume();
extern void Screen_Fade(ShWidget *w, u8 v);
extern int rand();
extern u16 g_Buttons[16];
extern u16 g_ButtonStart;
extern u8 g_ScreenDarkness; /* how far faded out */
#ifdef OVL_BP
extern s32 TextMenu_Run();
extern u8 *g_PauseLines[6];
extern s16 g_PauseX, g_PauseY;
#endif
#if defined(OVL_BP) || defined(OVL_HP)
extern u8 g_EndDarkness; /* how far the course behind the results is darkened */
extern void Screen_FadeLate(ShWidget *w, u8 v);
#endif
#ifdef OVL_HP
extern s32 Judges_ShowMarks();
#endif
#ifdef OVL_TM
extern s32 Park_GetGrade(void);
#endif
#ifdef OVL_SBC2
extern s32 g_PlaceNeeded;
#endif
#if defined(OVL_OMT) || defined(OVL_SBC1)
extern s32 SixScores_Draw();
extern void Trick_LosePoints();
#endif
#define H(p, o) (*(s16 *)((p) + (o)))
#define W(p, o) (*(s32 *)((p) + (o)))

#ifdef NON_MATCHING
/* Half of his speed is gone */
static void _finish_slow(u8 *r) {
    W(r, RIDER_VELOCITY) /= 2;
    W(r, RIDER_VELOCITY + 8) /= 2;
}

/* One frame of riding on after the finish. *left counts the frames on the
   ground; the first `*wait` frames he only rolls. Returns the buttons used. */
static u32 _finish_ride(u8 *r, u8 *r2, s32 *left, s32 *wait) {
    u32 keys;

    if (*wait != 0) {
        --*wait;
        keys = 0;
    } else if (H(r, RIDER_AIR) == 0) {
        --*left;
        keys = g_Buttons[2] | g_Buttons[6];
    } else {
        keys = g_Buttons[6];
    }
    W(r, RIDER_KEYS) = keys;
    if (r2 != NULL) {
        W(r2, RIDER_KEYS) = keys;
    }
    Rider_Move(r, 0, 0);
    if (r2 != NULL) {
        Rider_Move(r2, 0, 0);
    }
    return keys;
}

#ifdef STAGES
/* He rides on until he has been on the ground for 30 frames */
static u32 _finish_stop(u8 *r, u8 *r2) {
    s32 left = 30;
    s32 wait = 0;
    u32 keys;

    do {
        Race_StartFrame();
        RacePads_Swap(RacePads_Read());
        keys = _finish_ride(r, r2, &left, &wait);
        SPEEDS(2);
        BOARD_SOUND(r, W(r, RIDER_MOVED));
        Race_DrawFrame(5, 5, -1);
    } while (left != 0);
    BoardSound_Stop(0);
    return keys;
}

/* All riders stand still */
static void _finish_stand(void) {
    s32 i;

    for (i = 0; i < RIDERS; i++) {
        POSE(g_Riders[i], 0x24, 2, 0);
    }
}
#endif

#ifndef OVL_BP
typedef struct {
    s32 anim[2]; /* the first one, then the one that repeats */
    s32 which;
    s32 step;
} FinishPose;

static void _finish_set_pose(FinishPose *p, s32 anim) {
    p->anim[0] = anim;
    p->anim[1] = anim + 1;
    p->which = 0;
    p->step = 1;
}

/* The riders pose; -1 = a first animation has just ended */
static s32 _finish_pose(FinishPose *pose) {
    s32 ended = 0;
    s32 i;

    for (i = 0; i < RIDERS; i++) {
        FinishPose *p = &pose[i];
        u8 *o = g_Riders[i];

        if (W(o, RIDER_POSE) == p->anim[0] && W(o, RIDER_FRAMES_LEFT) == -1) {
            p->which = 1;
            p->step = 2;
            ended = -1;
        }
        POSE(o, p->anim[p->which], p->step, 0);
    }
    return ended;
}

/* The sound fades out together with the picture */
static void _finish_fade_sound(s32 *volume) {
    if (g_ScreenDarkness != 0 && *volume != 0) {
        Sound_SetVoiceVolume(0x100000, *volume);
        *volume -= 3;
        if (*volume < 0) {
            *volume = 0;
        }
    }
}
#endif

static u8 _finish_darker(u8 v, s32 most) {
    return v + 5 < most ? v + 5 : most;
}

#if defined(OVL_BP)
/* After the finish of the board park: he rides on and stops, then the menu.
   Returns 0 = again, 1 or 2 = leave (TextMenu_Run's lines 5, 4 and 3). */
s32 Rider_PoseAtFinish(u8 *r, u8 *r2) {
    s32 result = 1;
    s32 choice = 2;
    u32 pad, before;

    H(r, RIDER_COUNT_FALLS) = 0;
    W(r, RIDER_BIG_WORD) = 0;
    W(r, RIDER_BIG_WORD_KIND) = 0;
    W(r, RIDER_CROUCHED) = 0;
    H(r, RIDER_JUMPING) = 0;
    _finish_slow(r);
    pad = _finish_stop(r, r2);

    g_EndDarkness = 0;
    while (choice == 2) {
        before = pad;
        Race_StartFrame();
        pad = RacePads_Read();
        RacePads_Swap(pad);
        if (g_EndDarkness == 0x60) {
            choice = TextMenu_Run(g_DrawTable[0], g_PauseLines, 6, g_PauseX, g_PauseY, pad, before);
        }
        Screen_FadeLate((ShWidget *)g_DrawTable[0], g_EndDarkness);
        _finish_stand();
        SPEEDS(2);
        Race_DrawFrame(5, 5, -1);
        g_EndDarkness = _finish_darker(g_EndDarkness, 0x60);
        switch (choice) {
        case 3:
            result = 2;
            break;
        case 4:
            result = 1;
            break;
        case 5:
            result = 0;
            break;
        default:
            choice = 2;
            break;
        }
    }

    g_ScreenDarkness = 0;
    do {
        Race_StartFrame();
        RacePads_Swap(RacePads_Read());
        Screen_FadeLate((ShWidget *)g_DrawTable[0], g_EndDarkness);
        Screen_Fade((ShWidget *)g_DrawTable[0], g_ScreenDarkness);
        _finish_stand();
        SPEEDS(2);
        Race_DrawFrame(5, 5, -1);
        if (g_EndDarkness != 0) {
            g_EndDarkness = g_EndDarkness > 5 ? g_EndDarkness - 5 : 0;
        } else {
            g_ScreenDarkness = _finish_darker(g_ScreenDarkness, 0xFF);
        }
    } while (g_ScreenDarkness != 0xFF);
    SpuSetKey(0, 0x100000);
    return result;
}

#elif defined(OVL_HP) || defined(OVL_TM)
/* After the finish in the half pipe and the trick park: he rides on and
   stops, the marks (or the grade) come, and he poses as they deserve */
s32 Rider_PoseAtFinish(u8 *r, u8 *r2) {
    FinishPose pose[RIDERS];
    s32 volume = 0x80;
    s32 cry = -1;
    s32 effect = 0xD;
    s32 anim, time;
    u32 pad, before;
#ifdef OVL_HP
    s32 total = -1;
    s32 hold = -1; /* 0 = all marks are there */

    W(r, RIDER_BIG_WORD) = 0;
    W(r, RIDER_BIG_WORD_KIND) = 0;
    Speaker_Say(0x2A);
#else
    s32 grade = Park_GetGrade(); /* 0 = the best */
#endif

    H(r, RIDER_COUNT_FALLS) = 0;
    W(r, RIDER_CROUCHED) = 0;
    H(r, RIDER_JUMPING) = 0;
    r[RIDER_SOUND] = 0;
    _finish_slow(r);
    pad = _finish_stop(r, r2);
    W(r, RIDER_TIME_LEFT) = -1;

#ifdef OVL_HP
    time = 120;
    g_EndDarkness = 0;
    do {
        s32 marks;

        Race_StartFrame();
        pad = RacePads_Read();
        RacePads_Swap(pad);
        marks = Judges_ShowMarks(0, hold);
        if (total < 0) {
            total = marks;
        }
        Screen_FadeLate((ShWidget *)g_DrawTable[0], g_EndDarkness);
        _finish_stand();
        SPEEDS(2);
        Race_DrawFrame(5, 5, -1);
        g_EndDarkness = _finish_darker(g_EndDarkness, 0x60);
        if (g_EndDarkness == 0x60) {
            hold = 0;
            time--;
        }
    } while (time > 0);
    if (total > 250) {
        anim = 0x5A;
        cry = rand() & 1 ? 0x2F : 0x30;
    } else if (total > 150) {
        anim = 0x5C;
    } else {
        anim = 0x5E;
        effect = 0xE;
        cry = rand() & 1 ? 0x39 : 0x3A;
    }
#else
    Speaker_Say(0xE);
    W(r, 0x7F4) = 0; /* the panel with the grade */
    W(r, 0x7F8) = grade;
    time = 75;
    do {
        Race_StartFrame();
        pad = RacePads_Read();
        RacePads_Swap(pad);
        _finish_stand();
        SPEEDS(2);
        Race_DrawFrame(5, 5, -1);
        time--;
    } while (time > 0);
    /* rand() only keeps the row of random numbers as it was */
    if (grade < 3) {
        anim = 0x5A;
        rand();
    } else if (grade < 8) {
        anim = 0x5C;
    } else {
        anim = 0x5E;
        effect = 0xE;
        rand();
    }
#endif

    _finish_set_pose(&pose[0], anim);
    Sound_PlayEffectOn(0x5CE, 0x100000, effect, volume);
    CRY(cry, g_Race->rider);
#ifdef OVL_HP
    time = -1; /* until the first animation has ended */
#else
    time = 120;
#endif
    g_ScreenDarkness = 0;
    do {
        before = pad;
        Race_StartFrame();
        pad = RacePads_Read();
        RacePads_Swap(pad);
        Screen_Fade((ShWidget *)g_DrawTable[0], g_ScreenDarkness);
#ifdef OVL_HP
        Judges_ShowMarks(0, hold);
        Screen_FadeLate((ShWidget *)g_DrawTable[0], g_EndDarkness);
        if (_finish_pose(pose)) {
            time = 240;
        }
#else
        _finish_pose(pose);
#endif
        SPEEDS(2);
        Race_DrawFrame(5, 5, -1);
        if (((pad ^ before) & pad & g_ButtonStart) != 0 && time > 0) {
            time = 0;
        }
        if (time == 0) {
#ifdef OVL_HP
            if (g_EndDarkness != 0) {
                g_EndDarkness = g_EndDarkness > 5 ? g_EndDarkness - 5 : 0;
            } else
#endif
            {
                g_ScreenDarkness = _finish_darker(g_ScreenDarkness, 0xFF);
            }
        }
        _finish_fade_sound(&volume);
        if (time > 0) {
            time--;
        }
    } while (g_ScreenDarkness != 0xFF);
    SpuSetKey(0, 0x100000);
    return 6;
}

#else
/* After the finish of a race: he rides on, stops, and the riders pose as
   their places (or his points) deserve, for three seconds or until START */
s32 Rider_PoseAtFinish(u8 *r, u8 *r2) {
    FinishPose pose[RIDERS];
    s32 left = 30;
    s32 wait = 0;
    s32 volume = 0x80;
    s32 cry = -1;
    s32 effect = 0xD;
    s32 time = 0;
    u32 pad = 0;
    u32 before;
#if defined(OVL_OMT) || defined(OVL_SBC1)
    ShTrick *trick = *(ShTrick **)(r + RIDER_TRICK_LIST);
    u8 *t = (u8 *)trick;
    s32 total = W(t, TRICK_TOTAL);
    s32 score[6];
    s32 shown = -1; /* frames of the score panel */

    H(r, RIDER_COUNT_FALLS) = 0;
    W(r, RIDER_BIG_WORD) = 0;
    W(r, RIDER_BIG_WORD_KIND) = 0;
    if (H(t, TRICK_MADE) == -1 && H(r, RIDER_TRICK_COUNT) != 0) {
        _finish_set_pose(&pose[0], 0x5A);
        cry = rand() & 1 ? 0x21 : 0x22;
    } else {
        _finish_set_pose(&pose[0], 0x5E);
        effect = 0xE;
        cry = rand() & 1 ? 0x23 : 0x24;
    }
    score[0] = score[1] = score[2] = score[3] = score[4] = score[5] = 0;
    if (total != 0) {
        score[0] = t[TRICK_SPEED];
        score[1] = H(t, TRICK_SPIN) + H(t, TRICK_FLIP) + t[TRICK_BACKSIDE] + H(t, TRICK_BOTH);
        score[2] = t[TRICK_FAKIE];
        score[3] = t[TRICK_GRABS] + t[TRICK_GRABS + 1] + t[TRICK_HOLD];
        score[4] = *(u16 *)(t + TRICK_LENGTH);
        score[5] = t[TRICK_LANDING];
    }
    _finish_slow(r);
    Sound_PlayEffectOn(0x5CE, 0x100000, effect, volume);
    if (g_Race->course == 12 && H(r, RIDER_TRICK_COUNT) != 0) {
        wait = 30;
    }
#else
    s32 i;
#ifdef OVL_SBC2
    s32 last = g_PlaceNeeded >= 0 ? g_PlaceNeeded + 1 : 8; /* the last good place */
#endif

    for (i = 0; i < RIDERS; i++) {
        u8 *o = g_Riders[i];
        s32 place = H(*(u8 **)(o + RIDER_START), 0x58);

        H(o, RIDER_COUNT_FALLS) = 0;
        W(o, RIDER_BIG_WORD) = 0;
#ifdef OVL_SBC2
        W(o, RIDER_BIG_WORD_KIND) = 0;
        if (place == 1 || place <= last) {
            _finish_set_pose(&pose[i], place == 1 ? 0x5A : 0x5C);
            if (i == 0) {
                cry = rand() & 1 ? 0x22 : 0x23;
            }
        } else {
            _finish_set_pose(&pose[i], 0x5E);
            if (i == 0) {
                cry = rand() & 1 ? 0x24 : 0x25;
                effect = 0xE;
            }
        }
#else
        if (place == 1) {
            _finish_set_pose(&pose[i], 0x5A);
            W(o, RIDER_BIG_WORD_KIND) = 1;
            if (i == 0) {
                cry = rand() & 1 ? 0x1A : 0x1B;
            }
        } else {
            _finish_set_pose(&pose[i], 0x5E);
            W(o, RIDER_BIG_WORD_KIND) = 10;
            if (i == 0) {
                cry = rand() & 1 ? -2 : -3; /* he says nothing */
                if (place != 2) {
                    effect = 0xE;
                }
            }
        }
#endif
        _finish_slow(o);
    }
    W(r, RIDER_BIG_WORD_KIND) = 0;
    Sound_PlayEffectOn(0x5CE, 0x100000, effect, volume);
#ifdef OVL_SBC2
    Speaker_Say(0xA);
#else
    Speaker_Say(0x13);
#endif
#endif
    W(r, RIDER_CROUCHED) = 0;
    H(r, RIDER_JUMPING) = 0;
    g_ScreenDarkness = 0;

    for (;; time++) {
        before = pad;
        Race_StartFrame();
        pad = RacePads_Read();
        RacePads_Swap(pad);
        Screen_Fade((ShWidget *)g_DrawTable[0], g_ScreenDarkness);
        if (left != 0) {
            pad = _finish_ride(r, r2, &left, &wait);
#ifdef OVL_SBC2
            W(g_Riders[2], RIDER_KEYS) = 0;
            Rider_Move(g_Riders[2], 0, 0);
#endif
            if (left == 0) {
                CRY(cry, g_Race->rider);
#if defined(OVL_OMT) || defined(OVL_SBC1)
                shown = 0;
#endif
            }
        } else {
            _finish_pose(pose);
        }
#if defined(OVL_OMT) || defined(OVL_SBC1)
        g_NextPrim = (u32 *)SixScores_Draw(g_DrawTable[0]->org + 3, g_NextPrim, score, &shown);
#endif
        SPEEDS(2);
        BOARD_SOUND(r, W(r, RIDER_MOVED));
        Race_DrawFrame(5, 5, -1);
        if (((pad ^ before) & pad & g_ButtonStart) != 0 && time < 180) {
            time = 180;
        }
        if (g_ScreenDarkness == 0xFF) {
            break;
        }
        if (time >= 180) {
            g_ScreenDarkness = _finish_darker(g_ScreenDarkness, 0xFF);
        }
        _finish_fade_sound(&volume);
#ifdef OVL_SBC2
        if (g_ScreenDarkness == 0xFF) {
            break;
        }
#endif
    }
    SpuSetKey(0, 0x100000);
#if defined(OVL_OMT) || defined(OVL_SBC1)
    if (total == 0) {
        Trick_LosePoints(trick);
        W(t, TRICK_TOTAL) = 0;
    }
#endif
#if defined(OVL_SBC1) || defined(OVL_SBC2)
    return -1;
#else
    return 6;
#endif
}
#endif
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PoseAtFinish);
#endif
#undef H
#undef W
#undef POSE
#undef SPEEDS
#undef BOARD_SOUND
#undef CRY
#undef STAGES
