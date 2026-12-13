/* for: bp free hp omt sbc1 sbc2 tm */
#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
/* what differs between the overlays */
#if defined(OVL_FREE) || defined(OVL_HP)
#define OFF_COURSE Rider_OffCourse
#define PUT_BACK Rider_PutBack
#else
#define OFF_COURSE Rider_OffCourse2
#define PUT_BACK Rider_PutBack2
#endif
#ifdef OVL_FREE
#define LEAVE_COURSE Rider_LeaveCourse
#define BOARD_SOUND Rider_UpdateBoardSound
#define SET_PLACES Race_SetPlaces
#else
#define LEAVE_COURSE Rider_LeaveCourse2
#define BOARD_SOUND Rider_UpdateBoardSound2
#define SET_PLACES Race_SetPlaces2
#endif
#if defined(OVL_FREE) || defined(OVL_SBC2)
#define DRAW_PANEL(mode) Race_MeasureSpeeds(mode, -1)
#define RIDER2 g_Riders[1]
#else
#define DRAW_PANEL(mode) Race_MeasureSpeeds2(mode, 0)
#define RIDER2 0
#endif
#if defined(OVL_OMT) || defined(OVL_SBC1)
#define SOUND_ON s_omt_8005F918
#else
#define SOUND_ON RaceSound_Resume
#endif
#if defined(OVL_TM) || defined(OVL_SBC2)
#define COUNTDOWN /* the riders stand at the start until it ends */
#endif
#if defined(OVL_OMT) || defined(OVL_SBC1)
#define ENDS_BY_ITSELF
#endif
/* voices: going too slowly for too long, ten seconds left (-1 = none) */
#if defined(OVL_BP) || defined(OVL_FREE)
#define SAY_SLOW 0x10
#define SAY_TEN 0x11
#elif defined(OVL_HP)
#define SAY_SLOW -1
#define SAY_TEN 0x38
#elif defined(OVL_TM)
#define SAY_SLOW -1
#define SAY_TEN 0xB
#elif defined(OVL_SBC2)
#define SAY_SLOW 7
#define SAY_TEN 8
#else
#define SAY_SLOW -1
#define SAY_TEN -1
#endif
/* size of a packet buffer */
#if RIDERS > 1
#define PACKETS 0x11940
#else
#define PACKETS 0x1D4C0
#endif
extern s32 g_RaceStage;   /* what is running: 2 = the race, 6 to 9 = watching */
extern s32 g_RaceEnd;    /* why the loop ends, 0 = it goes on */
extern ShSet12 *sd_comb_800A5AE0;
extern u32 g_TimeLimit;  /* time limit */
extern u8 *sd_comb_800A4A20[2]; /* packet buffers */
extern void *g_Camera;
extern u8 sd_comb_800A5D90;   /* how far faded out, 0..0xFF */
extern ShTile sd_comb_800A4A40;
extern ShPrim3 sd_comb_800A4A60;
extern s16 *sd_bp_8009FC88;
extern s32 sd_comb_800A5D24;
extern s16 sd_omt_8009AC60;
extern s32 g_PadUnplugged;  /* the controller was pulled out */
extern s32 sd_comb_800A5D3C;
extern s32 sd_comb_800A5D34;
extern char sd_comb_80098104[], sd_comb_8009810C[];
extern s16 sd_comb_800980D8, sd_comb_800980DA; /* place of the pause menu */
extern u8 *sd_comb_800A5EE0[6];
extern s16 *sd_comb_800A4A34; /* 10 spots: cross section, voice, still to say */
extern s16 sd_comb_8009A298[][2];
extern s32 g_RaceClock;  /* screen refreshes since the last frame */
extern s32 g_LinkState;
extern u8 *g_Riders[3];
extern s32 GsGetActiveBuff();
extern void ClearOTagR(u32 *ot, int n);
extern void GsSetWorkBase();
extern void Sound_PlayEffectOn();
extern void Sound_SetVoiceVolume();
extern void Sound_ClearPaused();
extern void SoundQueue_AddEffect();
extern void Music_Play();
extern void Music_Stop();
extern void Music_FadeOut();
extern s32 Link_SwapByte();
extern void func_8001E414();
extern void *Heap_Alloc();
extern s32 Heap_Free(void *ptr);
extern void BoardSound_Start();
extern void BoardSound_Stop();
extern void Race_ShowStart();
extern void Camera_SetView();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern void s_comb_80096D78();
extern void RaceSound_Pause();
extern void SOUND_ON(void);
extern void OFF_COURSE();
extern void PUT_BACK();
extern s32 Rider_Move();
extern void LEAVE_COURSE();
extern void BOARD_SOUND();
extern void SET_PLACES(void);
extern void s_comb_8009624C(s32 i, s32 on, u8 r, u8 g, u8 b);
extern void s_comb_80095F24();
extern s32 s_comb_80074750();
extern void s_comb_80074230(void);
extern void Speaker_Say();
extern s32 Rider_PassCheckpoint2();
extern void s_comb_80076814();
extern void Race_DrawFrame();
extern s32 s_comb_80073AFC();
extern void Rider_PoseAtEnd();
extern void s_comb_80074F6C();
#if defined(OVL_FREE) || defined(OVL_SBC2)
extern void Race_MeasureSpeeds();
#else
extern void Race_MeasureSpeeds2();
#endif
#if defined(OVL_SBC1)
extern void s_sbc1_8005FBB0(void);
#elif !defined(OVL_OMT) && !defined(OVL_SBC2)
extern s32 s_sbc1_8005FBB0();
#endif
#if defined(OVL_HP) || defined(OVL_FREE) || defined(OVL_OMT) || defined(OVL_SBC1)
extern s32 s_comb_800605A8(u8 *r);
#endif
#ifdef OVL_FREE
extern u16 g_ButtonSelect;  /* the button that switches the ghost */
extern void func_8005FBF0();
#endif
#ifdef OVL_BP
extern u16 g_ButtonSelect;
extern s32 sd_comb_8009FF9C;
#endif
#ifdef OVL_SBC1
extern S8005FBB0 *sd_sbc1_80090BFC;
extern s32 D_8008E620[8];
extern void func_8005F5C8();
extern s32 s_comb_800871EC();
#endif
#ifdef COUNTDOWN
extern s32 Rider_PushOff();
extern void Rider_PutAtStart();
extern void SnowSpray_Clear();
#endif
#ifdef OVL_TM
extern void func_800741FC();
#endif
#ifdef OVL_SBC2
extern S8005FBB0 *sd_sbc1_80090BFC; /* the championship's courses */
extern s16 D_8008CDF4[];      /* skill of each rider, in quarters */
extern u8 D_800910BA[];       /* finishing times of the 8 riders, 0x1288 apart */
extern s32 D_800580A4;
extern s32 g_Mirrored;
extern s32 Computer_PressButtons(s32 who, s16 node, s32 x, s32 z, s32 a4, s16 ang, s32 speed, s32 top, u16 air, s32 a9,
                           s32 side, s16 mirror);
extern void Race_BumpRiders(void);
extern void Racers_Move();
extern s32 func_800615B0();
#endif


#ifdef NON_MATCHING
/* Point the drawing at the buffers of this frame */
static void _race_buffers(void) {
    s32 buf = GsGetActiveBuff();
    s32 i;

    GsSetWorkBase(sd_comb_800A4A20[buf]);
    for (i = 0; i < 1; i++) {
        sd_comb_800A5D0C[i] = &sd_comb_800A49E4[i][buf];
        ClearOTagR(sd_comb_800A5D0C[i]->org, 0x800);
    }
}

/* Darken the whole screen by v */
static void _race_darken(s32 v) {
    u32 *entry = sd_comb_800A5D0C[0]->org + 3;
    ShTile *pk = (ShTile *)g_NextPrim;

    sd_comb_800A4A40.r = v;
    sd_comb_800A4A40.g = v;
    sd_comb_800A4A40.b = v;
    *pk = sd_comb_800A4A40;
    addPrim(entry, pk);
    g_NextPrim = (u32 *)(pk + 1);
    s_comb_80096D78(entry, &sd_comb_800A4A60);
}

/* How close rider i is to each of the others: for each one 3 = same cross
   section, 7 = one ahead, 30 = neither; the count starts when one is close */
static void _race_distances(void) {
    s32 i, j, k, near, node, other;
    u8 *e;

    for (i = 0; i < RIDERS; i++) {
        node = I16(g_Riders[i], 0x94);
        for (j = 0; j < RIDERS; j++) {
            if (i == j) {
                continue;
            }
            k = i < j ? j - 1 : j;
            e = g_Riders[i] + 0x7FC + k * 8;
            other = I16(g_Riders[j], 0x94);
            near = node == other ? 3 : node == other + 1 ? 7 : 30;
            if (near < 30) {
                I16(e, 6) = j;
            }
            I16(e, 4) = near;
            if (near >= 30) {
                I32(e, 0) = -1;
            } else if (I32(e, 0) < 0) {
                I32(e, 0) = 0;
            }
        }
    }
}

/* Move and draw rider i for this frame */
static void _race_rider(u8 *r, s32 i) {
    s16 *view = *(s16 **)(r + RIDER_CAMERA);
    s32 saved = 0;
    s32 pose;

    if (i != 0) {
        saved = sd_comb_800A5D3C;
        sd_comb_800A5D3C = 0;
    }
    pose = I16(r, RIDER_COUNT_FALLS);
    if (view[0] == 3) {
        I16(r, RIDER_COUNT_FALLS) = 0;
        OFF_COURSE(r, 0);
        view[3] = -1;
    } else if (view[0] == 4 && *(s8 *)(r + RIDER_WHO) <= 0) {
        I16(r, RIDER_COUNT_FALLS) = 0;
        PUT_BACK(r, 0, -1);
    } else {
        if (view[3] != 0) {
            Camera_SetView(r, view[1]);
            view[3] = 0;
        }
        view[1] = view[0];
        Rider_Move(r, 0, 0);
        if (I16(r, RIDER_GONE) != 0) {
            LEAVE_COURSE(r, 0x3C, r + RIDER_POS);
        }
    }
    if (i != 0) {
        sd_comb_800A5D3C = saved;
    }
    I16(r, RIDER_COUNT_FALLS) = pose;
    /* keep the angles within -0x800..0x7FF */
    I16(r, RIDER_YAW) = (s32)((u32)I16(r, RIDER_YAW) << 20) >> 20;
    I16(r, RIDER_TILT) = (s32)((u32)I16(r, RIDER_TILT) << 20) >> 20;
}

/* The main loop of a race. mode: 2 = the race itself, 6 = replay, 7, 8 and 9
   = replay, demo and ending pictures; these last `time` frames and the
   buttons come from the recording. Returns the next mode for the caller.
   state: 0 = racing, 1 = pause without the menu, 2 = pause menu, 3 =
   watching. */
s32 Race_Loop(s32 mode, s32 time) {
    u8 *r = g_Riders[0];
    ShRace *race = g_Race;
    s16 late[2];           /* frames left to run once the time is up */
    s32 state, resume;     /* resume: the state a pause goes back to */
    s32 playing;
    s32 choice = -1;       /* of the pause menu */
    s32 who = -1;          /* which controller drives it: -1 = first, 0 = second */
    u32 pad = 0, old_pad, hit;
    u32 pad2 = 0, old_pad2, hit2;
    s32 last_left = 0;
    s32 slow = 150;
    s32 fade = 5;          /* a frame, at the end of watching */
    s32 fade_at;
    s16 wind = 0;
    s32 res = 0;
    s32 i, j;
#ifdef COUNTDOWN
    s16 music = 0;
#endif
#ifdef ENDS_BY_ITSELF
    s16 faded = 0;
#endif
#ifdef OVL_FREE
    s16 ghost = -(I16(race, 0x20) != 0);
#endif
#ifdef OVL_SBC2
    s32 board_a[16], board_b[16];
#endif

    late[0] = late[1] = 150;
    fade_at = time - 51;
    g_RaceStage = mode;
    Sound_PlayEffectOn(0x5CE, 0x100000, 0x21, 0);
    BoardSound_Start(4, 0);
    g_TimeLimit = I32(r, RIDER_SPLITS) + *(s32 *)sd_comb_800A5AE0;
#ifdef OVL_SBC2
    {
        u32 more = I32((u8 *)sd_sbc1_80090BFC + race->rider * 0xA8, 0x9C);
        s32 round = *(s16 *)sd_sbc1_80090BFC;

        if (g_TimeLimit < ~more) {
            g_TimeLimit += more;
        }
        if (round >= I16(race, 0x2A) - 1) {
            Speaker_Say(0x11);
        } else if (round == 0 || round == 2 || round == 8) {
            Speaker_Say(0xD);
        } else if (round == 1 || round == 3 || round == 6) {
            Speaker_Say(0xE);
        } else if (round == 4 || round == 5) {
            Speaker_Say(0xF);
        } else {
            Speaker_Say(0x10);
        }
    }
#elif defined(OVL_TM)
    Speaker_Say(0);
#elif defined(ENDS_BY_ITSELF)
    Music_Play(0xE, 2);
#endif
#ifdef OVL_SBC1
    func_8005F5C8(-1);
    s_comb_800871EC(1, sd_sbc1_80090BFC, D_8008E620, race->rider);
#endif
    sd_comb_800A4A20[0] = Heap_Alloc(PACKETS);
    if (sd_comb_800A4A20[0] != 0) {
        sd_comb_800A4A20[1] = Heap_Alloc(PACKETS);
    }
    Link_SwapByte(-1, 2);
    if (time == 0) {
        g_RaceStage = 2;
    }
    if (g_RaceStage == 2) {
        state = 0;
#if defined(OVL_FREE) || defined(OVL_HP) || defined(ENDS_BY_ITSELF)
        Race_ShowStart(r, RIDER2, 4);
#endif
        for (i = 0; i < RIDERS; i++) {
            u8 *o = g_Riders[i];

            /* past the start: first time limit */
            I16(o, RIDER_CHECKPOINT)++;
            I32(o + I16(o, RIDER_CHECKPOINT) * 4, RIDER_SPLITS) = 0;
        }
    } else {
#ifdef OVL_FREE
        if (g_RaceStage == 6) {
            func_8005FBF0(r);
        }
#endif
        state = 3;
        if (g_RaceStage != 8) {
            Camera_SetView(r, 5);
        }
#ifndef COUNTDOWN
        Race_ShowStart(r, RIDER2, 3);
#endif
        fade = 0xFF / (time - fade_at);
    }
    for (i = 0; i < RIDERS; i++) {
        for (j = 2; j >= 0; j--) {
            I32(g_Riders[i] + j * 0x58, 0x28) = 0;
        }
    }
    resume = state;
    ((s16 *)g_Camera)[1] = ((s16 *)g_Camera)[0];
    playing = state != 3;
#if !defined(COUNTDOWN) && !defined(ENDS_BY_ITSELF)
    if (race->pad16 >= 0) {
        Music_Play(race->pad16, 2);
    }
#endif

    while (g_RaceEnd == 0) {
        _race_buffers();
        old_pad = pad;
        pad = RacePads_Read();
        old_pad2 = pad2;
        pad2 = RacePads_Swap(pad);
        hit = (pad ^ old_pad) & pad;
        hit2 = (pad2 ^ old_pad2) & pad2;

        for (i = 0; i < RIDERS; i++) {
            u8 *o = g_Riders[i];
            s32 recorded = *(u16 *)(o + I32(o, RIDER_TIME) * 2 + RIDER_RECORD_KEYS);

            if (g_RaceStage >= 6 && g_RaceStage < 9) {
                I32(o, 0x28) = recorded;
            } else if (i == 0) {
                I32(o, 0x28) = pad;
            } else {
#ifdef OVL_SBC2
                /* the computer presses the buttons */
                s32 back = I32(o, RIDER_START_SWITCH);
                s32 ang = I16(o, 0x1DA);
                s32 rank = (*(u8 **)(o + RIDER_START))[3];
                s32 good = -(D_8008CDF4[rank] / 4 >= 2);

                if (back != 0) {
                    ang = (s32)((u32)(ang + 0x800) << 20) >> 20;
                }
                if (I32(o, 0x71C) == 0 && good == 0 && I16(o, RIDER_SWITCH) != back) {
                    ang = (s32)((u32)(ang + 0x800) << 20) >> 20;
                }
                I32(o, 0x28) = Computer_PressButtons(rank, I16(o, 0x94), I32(o, 0x84), I32(o, 0x8C), I16(o, RIDER_SNOW_NOW), ang,
                                               I32(o, RIDER_SPEED), I32(o, RIDER_TOP_SPEED), I16(o, 0x3E), good, I16(o, RIDER_WOBBLE),
                                               *(s16 *)&g_Mirrored);
#else
                I32(o, 0x28) = I32(o, RIDER_RECORD) != 0 ? recorded : pad;
#endif
            }
        }

        if (sd_comb_800A5D90 != 0) {
            _race_darken(sd_comb_800A5D90);
        }
        if (r[RIDER_DARK] != 0) {
            _race_darken(r[RIDER_DARK]);
        }

        if (g_RaceStage == 2) {
            if (pad & 0x20) {
                if (sd_bp_8009FC88[1] != 0 && (hit & 1)) {
                    sd_comb_800A5D24 = -(sd_comb_800A5D24 == 0);
                }
                if (sd_bp_8009FC88[0] != 0 && (hit & 2)) {
                    sd_omt_8009AC60 = -(sd_omt_8009AC60 != -1);
                }
            }
        } else {
            s32 skip = 0;

            if (sd_comb_800A5D90 == 0) {
                if (g_RaceStage == 8) {
                    skip = (hit & 0x8F0) != 0;
                } else {
                    skip = ((hit | hit2) & 0x800) != 0;
                }
            }
            if (skip) {
                s32 end = I16(r, RIDER_FINISH);

                fade_at = I32(r, RIDER_TIME);
                if (end < fade_at + 0xFF / fade && end != fade_at) {
                    fade = 0xFF / (end - fade_at);
                }
            }
            if (I32(r, RIDER_TIME) >= fade_at) {
                s32 v;

                if (I32(r, RIDER_TIME) == fade_at) {
                    Music_FadeOut(4, 0xFF);
                }
                v = sd_comb_800A5D90 + fade;
                if (v >= 0x100) {
                    v = 0xFF;
                }
                sd_comb_800A5D90 = v;
                if (v == 0xFF) {
                    g_RaceEnd = 3;
                }
            }
        }

        if (g_PadUnplugged != 0 && state == 0 && *(s16 *)g_Camera != 3
#ifdef COUNTDOWN
            && I16(*(u8 **)(r + RIDER_START), 0x64) < 0
#endif
        ) {
            state = 2;
            resume = 0;
            choice = -1;
            who = -1;
            RaceSound_Pause();
        }
#if defined(OVL_BP)
        if (hit & g_ButtonSelect) {
            sd_comb_8009FF9C = -(sd_comb_8009FF9C == 0);
        }
#elif defined(OVL_FREE)
        if (hit & g_ButtonSelect) {
            ghost = -(ghost == 0);
        }
#endif

        switch (state) {
        case 0:
        case 3:
            if (playing && *(s16 *)g_Camera != 3) {
                if ((hit & 0x800)
#ifdef COUNTDOWN
                    && I16(r, RIDER_WAITING) == 0
#endif
                ) {
                    resume = state;
                    state = 2;
                    choice = -1;
                    who = -1;
                }
                if (state == 1 || state == 2) {
                    SoundQueue_AddEffect(0x16, 0x80);
                    RaceSound_Pause();
                }
            }
#ifdef OVL_SBC2
            if (I16(*(u8 **)(r + RIDER_START), 0x64) < 0) {
                Race_BumpRiders();
            }
#endif
            for (i = 0; i < RIDERS; i++) {
                u8 *o = g_Riders[i];
#ifdef COUNTDOWN
                u8 *rec = *(u8 **)(o + RIDER_START);
                s32 count = I16(rec, 0x64);

                if (count >= 0) {
                    s32 t = I16(o, RIDER_PUSH_OFF);

                    if (i != 0) {
                        sd_comb_800A5D3C = 0;
                    }
                    if (count > 60) {
                        I16(o, RIDER_PUSH_OFF) = Rider_PushOff(o, t, -1);
                    } else {
                        if (count == 60) {
                            Rider_PutAtStart(o, race->course, I16(rec, 0x58) % 2 != 0 ? -1 : 1);
                            SnowSpray_Clear(I32(o, RIDER_SPRAY));
                            t = -2;
                        }
                        I16(o, RIDER_PUSH_OFF) = Rider_PushOff(o, t, 0);
                        if (I16(o, RIDER_PUSH_OFF) == 0) {
                            I16(o, RIDER_WAITING) = 0;
                        }
                    }
#ifdef OVL_TM
                    if (count == 0) {
                        func_800741FC();
                    }
#endif
                    continue;
                }
                I16(o, RIDER_WAITING) = 0;
                if (i == 0 && music == 0) {
                    /* off they go */
                    Music_Stop();
                    if (race->pad16 >= 0) {
                        Music_Play(race->pad16, 2);
                    }
                    music = -1;
                }
#endif
                _race_rider(o, i);
            }
#if !defined(OVL_BP) && !defined(ENDS_BY_ITSELF)
            if (g_RaceClock >= 0) {
                g_RaceClock++;
            }
#endif
            break;
        case 1:
            if ((hit | hit2) & 0x800) {
                state = resume;
                SOUND_ON();
                who = -1;
            }
            if ((hit | hit2) & 0x100) {
                state = 2;
                who = -((hit & 0x100) != 0);
            }
            break;
        case 2:
            s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
            s_comb_80095F24(sd_comb_800A5D0C[0]->org + 3, sd_comb_800A5D34, sd_comb_80098104, -1, 0xD, 0);
            if (who == -1) {
                choice = s_comb_80074750(sd_comb_800A5D0C[0], sd_comb_800A5EE0, 6, sd_comb_800980D8,
                                         sd_comb_800980DA, pad, old_pad);
            } else if (who == 0) {
                choice = s_comb_80074750(0, sd_comb_800A5EE0, 6, sd_comb_800980D8, sd_comb_800980DA, pad2, old_pad2);
            }
            switch (choice) {
            case -1:
                break;
            case 3:
#ifdef OVL_SBC2
                g_RaceEnd = (hit & 0x40) ? 6 : 7;
#else
                g_RaceEnd = 1;
#endif
                break;
            case 4:
                g_RaceEnd = 2;
                break;
            case 5:
                g_RaceEnd = 3;
                break;
            default:
                s_comb_80074230();
                state = resume;
                choice = -1;
                who = -1;
                SOUND_ON();
                break;
            }
            break;
        }

        DRAW_PANEL(g_RaceStage);
        BOARD_SOUND(r, I32(r, RIDER_MOVED));
        SET_PLACES();
        _race_distances();
#ifdef OVL_SBC2
        Racers_Move(-(state != resume), 0);
#endif

        switch (g_RaceStage) {
        case 2:
            if (I32(r, RIDER_SPEED) * 36 / 10 * 17 / 11 < I32(r, RIDER_TOP_SPEED) >> 1) {
                if (state == resume && I16(*(u8 **)(r + RIDER_START), 0x64) <= 0) {
                    slow--;
                }
            } else {
                slow = 150;
            }
            if (slow == 0) {
                Speaker_Say(SAY_SLOW);
                slow = 150;
            }
            if (g_RaceClock >= 0) {
                g_TimeLimit = Rider_PassCheckpoint2(g_TimeLimit, g_RaceClock * 33);
            }
            for (i = 0; i < 1; i++) {
                u8 *o = g_Riders[i];
                s32 n = I16(o, RIDER_CHECKPOINT);
                s32 left;

                if (n <= 0) {
                    continue;
                }
                left = g_TimeLimit - I32(o + (n < 4 ? n : 3) * 4, RIDER_SPLITS);
                if (left >= 0) {
                    I32(o, RIDER_TIME_LEFT) = left;
                    if (left / 1000 == 10 && last_left / 1000 != 10) {
                        Speaker_Say(SAY_TEN);
                    }
                    late[i] = 30;
                } else {
#ifdef OVL_TM
                    g_RaceEnd = 5;
#endif
                    if (state == resume) {
                        u16 how = **(u16 **)(o + RIDER_CAMERA);

                        if (how != 3 && how != 4) {
                            if (late[i] > 0) {
                                I32(o, RIDER_VELOCITY) /= 2;
                                I32(o, RIDER_VELOCITY + 0x8) /= 2;
                            } else {
                                g_RaceEnd = 4;
                            }
#ifdef ENDS_BY_ITSELF
                            g_RaceEnd = 5;
#endif
                        }
                        late[i]--;
                    }
                    I32(o, RIDER_TIME_LEFT) = 0;
                }
                if (i == 0) {
                    last_left = left;
                }
            }
            for (i = 0; i < 10; i++) {
                s16 *spot = &sd_comb_800A4A34[i * 3];
                s16 say;

                if (spot[2] != 0 && I16(r, RIDER_LAST_PIECE) == spot[0] && I16(r, 0xEC) != I16(r, RIDER_LAST_PIECE)) {
                    say = spot[1];
                    spot[2] = 0;
#if defined(OVL_BP)
                    if (say != 4) {
                        Speaker_Say(say);
                    }
#elif defined(OVL_SBC2)
                    if (say != -1) {
                        Speaker_Say(say);
                    }
#elif defined(OVL_FREE)
                    if (say == 4 || say == 0xD) {
                        I32(r, RIDER_SIGN) = 0;
                    }
                    Speaker_Say(say);
#else
                    if (say == -1) {
                        I32(r, RIDER_SIGN) = 0;
                    }
                    Speaker_Say(say);
#endif
                }
            }
            /* a background sound along part of two courses */
            if (race->course == 2 || race->course == 9) {
                s32 at = I16(r, 0x3C);
                s16 *part = sd_comb_8009A298[race->course];

                if (at >= part[0] && at <= part[1]) {
                    wind++;
                } else {
                    wind -= 5;
                }
            }
            if (wind > 0x80) {
                wind = 0x80;
            }
            if (wind < 0) {
                wind = 0;
            }
            Sound_SetVoiceVolume(0x100000, state == resume ? wind : 0);
            break;
        case 6:
        case 7:
        case 9:
            if (I32(r, RIDER_TIME) >= time) {
                g_RaceEnd = 3;
            }
            break;
        case 8:
            if (I32(r, RIDER_TIME) >= time) {
                g_RaceEnd = 3;
            }
            s_comb_8009624C(sd_comb_800A5D34, 0, 0x40, 0x40, 0x80);
            s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
            if (I32(r, RIDER_TIME) & 0x30) {
                s_comb_8009624C(sd_comb_800A5D34, 0, 0x40, 0x40, 0x80);
                s_comb_80076814(sd_comb_800A5D0C[0]);
                s_comb_80095F24(sd_comb_800A5D0C[0]->org + 3, sd_comb_800A5D34, sd_comb_8009810C, -1, 0xE, 0);
                s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
            }
            break;
        }

#ifdef OVL_FREE
        Race_DrawFrame(state, resume, g_RaceStage != 8 ? ghost : 0);
#else
        Race_DrawFrame(state, resume, -1);
#endif
#ifdef ENDS_BY_ITSELF
        if (resume == 0 && I32(r, RIDER_JUMP_POINTS) >= 0) {
            g_RaceEnd = 5;
        }
        if (faded == 0 && resume == 0 && I32(r, RIDER_IN_JUMP) == -1) {
            Music_FadeOut(0x20);
            faded = -1;
        }
#endif
#if defined(OVL_BP) || defined(OVL_HP) || defined(ENDS_BY_ITSELF)
        if (I16(*(u8 **)(r + RIDER_START), 0x66) == 0) {
            g_RaceEnd = 5;
        }
#endif
        if (g_LinkState == -1) {
            g_RaceEnd = 3;
            func_8001E414();
        }
    }

    if (g_RaceStage == 6) {
        g_RaceEnd = 8;
    }
    Music_FadeOut(4);
    SpuSetKey(0, 0x1880FF);
    switch (g_RaceEnd) {
    case 5: /* finished */
        I16(r, RIDER_FINISH) = I32(r, RIDER_TIME);
#if defined(OVL_FREE)
        {
            s32 place = 1;

            for (i = 1; i < RIDERS; i++) {
                if (I16(g_Riders[i], RIDER_CHECKPOINT) >= 4) {
                    place++;
                }
            }
            I16(r, RIDER_PLACE) = place;
        }
#elif defined(OVL_SBC2)
        {
            u8 *rec = *(u8 **)(r + RIDER_START);
            s32 mine = I16(rec, 0x66);
            s32 place = 1;

            for (i = 1; i < 8; i++) {
                s32 t = I16(D_800910BA, i * 0x1288);

                if (t > 0 && t < mine) {
                    place++;
                }
            }
            I16(r, RIDER_PLACE) = place;
            I16(rec, 0x58) = place;
        }
#endif
        res = s_comb_80073AFC(r, RIDER2);
        break;
    case 4: /* out of time */
    case 6:
    case 7: /* given up */
        BoardSound_Stop(0);
#if defined(OVL_FREE)
        Rider_PoseAtEnd(r, RIDER2, g_RaceEnd == 6 ? -1 : g_RaceEnd == 7 ? -2 : 0);
#elif defined(OVL_SBC2)
        Rider_PoseAtEnd(r, RIDER2, g_RaceEnd == 7 ? -2 : 0);
#else
        Rider_PoseAtEnd(r, 0, 0);
#endif
        _race_buffers();
        res = -2;
        break;
    case 8:
        res = -1;
        break;
    case 1:
        res = 2;
        break;
    case 2:
        res = 1;
        break;
    }
    if (g_RaceStage == 2) {
        s_comb_80074F6C(*(u8 **)(r + RIDER_TRICK_LIST) + I16(r, RIDER_TRICK_COUNT) * 0x34);
    }
    DrawSync(0);
    Heap_Free(sd_comb_800A4A20[0]);
    Heap_Free(sd_comb_800A4A20[1]);
    Music_Stop();
    SpuSetKey(0, 0x7F0000);
#ifdef OVL_FREE
    I16(g_Race, 0x20) = ghost;
#endif
    if (g_RaceEnd == 5) {
        for (i = 0; i < RIDERS; i++) {
            I16(g_Riders[i], RIDER_RECORD_END) = I32(g_Riders[i], RIDER_TIME);
        }
    }
    res = (s16)res;
#if defined(OVL_BP)
    if (res == -1) {
        res = s_sbc1_8005FBB0(r);
    }
#elif defined(OVL_HP) || defined(OVL_FREE)
    if (res == -1) {
        res = s_comb_800605A8(r);
    } else if (res == -2) {
        res = s_sbc1_8005FBB0(r);
    }
#elif defined(OVL_OMT)
    if (res == -1) {
        res = s_comb_800605A8(r);
    }
#elif defined(OVL_SBC1)
    if (res != 0) {
        res = s_comb_800605A8(r);
    } else {
        s_sbc1_8005FBB0();
    }
#elif defined(OVL_TM)
    if (res != 0 && g_RaceEnd != 1) {
        res = s_sbc1_8005FBB0(I32(r, RIDER_SPLITS + 0x4) - I32(r, RIDER_SPLITS));
    }
#else
    res = func_800615B0(D_800580A4, board_a, board_b);
#endif
    Music_Stop();
    Sound_ClearPaused();
    SpuSetKey(0, 0x7F80FF);
    return (s16)res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_Loop);
#endif
#undef I16
#undef I32
#undef OFF_COURSE
#undef PUT_BACK
#undef LEAVE_COURSE
#undef BOARD_SOUND
#undef SET_PLACES
#undef DRAW_PANEL
#undef RIDER2
#undef SOUND_ON
#undef COUNTDOWN
#undef ENDS_BY_ITSELF
#undef SAY_SLOW
#undef SAY_TEN
#undef PACKETS
