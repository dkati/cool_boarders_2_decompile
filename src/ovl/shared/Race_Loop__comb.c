/* for: comb vs */
/* The main loop of a race of two: on two consoles with the link cable (COMB) or on one screen in
   two parts (VS) */
#ifdef OVL_VS
#define PACKETS 0x13880 /* size of a packet buffer */
#define SAY_SLOW -1     /* voices: going too slowly for too long, ten seconds left (-1 = none) */
#define SAY_TEN 4
extern s16 g_WindPart[2]; /* from and to which piece the wind blows on course 2 */
#else
#define PACKETS 0x11940
#define SAY_SLOW 0x11
#define SAY_TEN 0x12
extern s16 g_WindPieces[][2];
#endif
extern s32 g_RaceStage;   /* what is running: 2 = the race, 6 to 9 = watching */
extern s32 g_RaceEnd;    /* why the loop ends, 0 = it goes on */
extern ShSet12 *g_SectionTimes;
extern u32 g_TimeLimit;
extern u8 *g_PacketBuffers[2];
extern void *g_Camera;
extern u8 g_ScreenDarkness;   /* how far faded out, 0..0xFF */
extern ShTile g_FadeTile;
extern ShPrim3 g_FadeMode;
extern s16 *g_DebugSwitches;
extern s32 g_ShowTrickDebug;
extern s16 g_ShowTrickNames;
extern s32 g_PadUnplugged, g_OtherPadUnplugged; /* a controller was pulled out */
extern s32 g_StartR1Switch;
extern char g_PauseText[], g_PauseHintText[];
extern s16 g_PauseX, g_PauseY; /* place of the pause menu */
extern u8 *g_PauseLines[6];
extern s16 *g_CourseTalk; /* 10 spots: cross section, voice, still to say */
extern s32 g_RaceClock;  /* screen refreshes since the last frame */
extern s32 g_LinkState;  /* 1 = this console leads, 2 = it follows, -1 = the link is broken */
extern s32 g_ScoreKind;  /* 1 boost, 2 time, 3 tricks, 4 the total */
extern s32 g_CatchUpRider, g_CatchUpSpeed; /* who is behind (-1 = player 1, -2 = player 2) and how much faster he is */
extern s32 g_MatchWinner;
extern void Race_StartFrame(void);
extern void Sound_PlayEffectOn();
extern void Sound_SetVoiceVolume();
extern void Sound_ClearPaused();
extern void SoundQueue_AddEffect();
extern void Music_Play();
extern void Music_Stop();
extern void Music_FadeOut();
extern s32 Link_SwapByte();
extern void VsCounts_Clear();
extern void *Heap_Alloc();
extern s32 Heap_Free(void *ptr);
extern void BoardSound_Start();
extern void BoardSound_Stop();
extern void Race_ShowStart();
extern void Camera_SetView();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern void Draw_AddMode();
extern void RaceSound_Pause();
extern void RaceSound_Resume(void);
extern void Rider_OffCourse();
extern void Rider_PutBack();
extern s32 Rider_Move();
extern s32 Rider_RideOut(Rider *r, s32 t);
extern void Rider_LeaveCourse();
extern void Rider_UpdateBoardSound();
extern void Race_BumpRiders(void);
extern s32 Course_Progress();
extern void Race_SetPlaces(void);
extern void Text_DrawInGrid();
extern s32 TextMenu_Run();
extern void TextMenu_Reset(void);
extern void Speaker_Say();
extern s32 Rider_PassCheckpoint();
extern s16 Race_FinalPlace(Rider *p);
extern void Hud_DrawDemoPicture();
extern void Race_DrawFrame();
extern void Race_DecideWinner(Rider *a, Rider *b, s32 out);
extern s32 Rider_PoseAtFinish();
extern void Rider_PoseAtEnd();
extern void Trick_Clear();
extern void Race_MeasureSpeeds();
extern s32 Run_Finished();
extern s32 Run_GivenUp(Rider *p);

#ifdef PORT
#include "../port/state.h"
extern s32 port_state_loading(void); /* port/state.c */
extern s32 port_state_point(StateVar *v, s32 count, s32 paused);
extern void port_pause_lines(u8 **from, u8 **to);
extern s32 port_pause_choice(s32 line);
extern s32 g_BoardSurface;
#define PAUSE_LINES lines
#define PAUSE_COUNT 8
#include "ovl/shared/to_finish.h"
#else
#define PAUSE_LINES g_PauseLines
#define PAUSE_COUNT 6
#endif

#ifdef NON_MATCHING
/* Darken what a table draws to by v */
static void _race_darken(DrawTable *table, s32 v) {
    u32 *entry = table->org + 3;
    ShTile *pk = (ShTile *)g_NextPrim;

    if (v == 0) {
        return;
    }
    g_FadeTile.r = v;
    g_FadeTile.g = v;
    g_FadeTile.b = v;
    *pk = g_FadeTile;
    addPrim(entry, pk);
    g_NextPrim = (u32 *)(pk + 1);
    Draw_AddMode(entry, &g_FadeMode);
}

/* How close rider i is to the other: 3 = same cross section, 7 = one ahead, 30 = neither; the count
   starts when one is close */
static void _race_distances(void) {
    s32 i;

    for (i = 0; i < RIDERS; i++) {
        RiderNear *e = &g_Riders[i]->near[0];
        s32 node = g_Riders[i]->last.piece;
        s32 other = g_Riders[!i]->last.piece;
        s32 near = node == other ? 3 : node == other + 1 ? 7 : 30;

        e->distance = near;
        if (near == 30) {
            e->frames = -1;
        } else {
            e->who = !i;
            if (e->frames < 0) {
                e->frames = 0;
            }
        }
    }
}

/* The rider behind gets faster the further he is behind ("boost" in the match's settings) */
static void _race_catch_up(Rider *r, Rider *r2) {
    s32 ahead;

    g_CatchUpSpeed = 0;
    if (g_CatchUpRider == 0) {
        return;
    }
    ahead = Course_Progress(g_Race->course, r->last.piece) - Course_Progress(g_Race->course, r2->last.piece);
    g_CatchUpRider = ahead < 0 ? -1 : -2;
    if (ahead < 0) {
        ahead = -ahead;
    }
    if (ahead < 3) {
        g_CatchUpRider = 1; /* nobody now */
    } else {
        g_CatchUpSpeed = ahead < 5 ? 0x1199 : 0x1266;
    }
}

/* Move rider i for this frame. *out counts the frames he rides on after his finish. */
static void _race_rider(Rider *r, s32 i, s32 *out) {
    Camera *view = r->camera;
    s32 saved = 0;
    s32 falls = r->countFalls;

#ifdef PORT
    if ((r->now.keys & 0xFFFF) == TO_FINISH_KEYS && r->record.finish == 0) {
        _to_finish(r);
    }
#endif
    if (i != 0) {
        saved = g_StartR1Switch;
        g_StartR1Switch = 0;
    }
    if (view->view == 3) {
        r->countFalls = 0;
        Rider_OffCourse(r, 0);
        view->viewAway = -1;
    } else if (view->view == 4 && r->who <= 0) {
        r->countFalls = 0;
        Rider_PutBack(r, 0, -1);
    } else {
        if (view->viewAway != 0) {
            Camera_SetView(r, view->lastView);
            view->viewAway = 0;
        }
        view->lastView = view->view;
        if (r->record.finish != 0) {
            *out = Rider_RideOut(r, *out);
        } else {
            Rider_Move(r, -(g_ScoreKind == 2), g_CatchUpRider == (i == 0 ? -1 : -2) ? g_CatchUpSpeed : 0);
        }
        if (r->gone != 0) {
            Rider_LeaveCourse(r, 0x3C, r->now.pos);
        }
    }
    if (i != 0) {
        g_StartR1Switch = saved;
    }
    r->countFalls = falls;
    /* keep the angles within -0x800..0x7FF */
    r->turn.vy = (s32)((u32)r->turn.vy << 20) >> 20;
    r->tilt = (s32)((u32)r->tilt << 20) >> 20;
}

/* Who pressed START and drives the pause menu: -1 = this console's player, 0 = the other one */
static s32 _race_who(s32 mine, s32 others) {
#ifdef OVL_COMB
    if (mine && others) {
        return -(g_LinkState == 1);
    }
#endif
    return -(mine != 0);
}

/* mode: 2 = the race itself, 6 = replay, 7, 8 and 9 = replay, demo and ending pictures; these last
   `time` frames and the buttons come from the recording. Returns the next mode for the caller.
   state: 0 = racing, 1 = pause without the menu, 2 = pause menu, 3 = watching. */
s32 Race_Loop(s32 mode, s32 time) {
    Rider *r = g_Riders[0], *r2 = g_Riders[1];
    ShRace *race = g_Race;
    s16 late[RIDERS];      /* frames left to run once the time is up */
    s32 out[RIDERS];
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
#ifdef PORT
    u8 *lines[PAUSE_COUNT]; /* of the pause menu, with those of port/state.c */
#endif

    for (i = 0; i < RIDERS; i++) {
        late[i] = 150;
        out[i] = 0;
    }
    fade_at = time - 51;
    g_RaceStage = mode;
    Sound_PlayEffectOn(0x5CE, 0x100000, 0x21, 0);
    BoardSound_Start(4, 0);
    g_TimeLimit = r->record.splits[0] + *(s32 *)g_SectionTimes;
    g_PacketBuffers[0] = Heap_Alloc(PACKETS);
    if (g_PacketBuffers[0] != 0) {
        g_PacketBuffers[1] = Heap_Alloc(PACKETS);
    }
    i = Link_SwapByte(-1, 2);
#ifdef OVL_COMB
    if ((i & 0xFF) != 2) {
        g_RaceEnd = 3;
    }
#endif
    if (time == 0) {
        g_RaceStage = 2;
    }
    if (g_RaceStage == 2) {
        state = 0;
#ifdef PORT
        if (!port_state_loading())
#endif
        Race_ShowStart(r, r2, 4);
        for (i = 0; i < RIDERS; i++) {
            Rider *o = g_Riders[i];

            /* past the start: first time limit */
            o->checkpoint++;
            o->record.splits[o->checkpoint] = 0;
        }
    } else {
        state = 3;
        if (g_RaceStage != 8) {
            Camera_SetView(r, 5);
        }
        Race_ShowStart(r, r2, 3);
        fade = 0xFF / (time - fade_at);
    }
    for (i = 0; i < RIDERS; i++) {
        for (j = 2; j >= 0; j--) {
            (&g_Riders[i]->now)[j].keys = 0;
        }
    }
    resume = state;
    ((s16 *)g_Camera)[1] = ((s16 *)g_Camera)[0];
    playing = state != 3;
    if (race->pad16 >= 0) {
        Music_Play(race->pad16, 2);
    }

    while (g_RaceEnd == 0) {
#ifdef PORT
        {
            s32 rider = sizeof(Rider), camera = sizeof(Camera), setup = sizeof(ShRace);
            StateVar vars[] = {
                {"Rider", &rider, 4, STATE_SIZE}, {"Camera", &camera, 4, STATE_SIZE}, {"ShRace", &setup, 4, STATE_SIZE},
                STATE_VAR(late), STATE_VAR(state), STATE_VAR(resume), STATE_VAR(playing), STATE_VAR(who),
                STATE_VAR(last_left), STATE_VAR(slow), STATE_VAR(fade), STATE_VAR(fade_at), STATE_VAR(wind),
                STATE_VAR(out),
            };

            if (port_state_loading()) {
                RaceSound_Pause(); /* of the race that has just begun */
            }
            if (port_state_point(vars, sizeof vars / sizeof vars[0], state == 1 || state == 2)) {
                race = g_Race;
                r = g_Riders[0];
                r2 = g_Riders[1];
                pad = pad2 = -1; /* what is held now has not just been pressed */
                g_BoardSurface = -1; /* its sound begins again */
                TextMenu_Reset();
            }
        }
#endif
        Race_StartFrame();
        old_pad = pad;
        pad = RacePads_Read();
        old_pad2 = pad2;
        pad2 = RacePads_Swap(pad);
        hit = (pad ^ old_pad) & pad;
        hit2 = (pad2 ^ old_pad2) & pad2;

        if (g_RaceStage >= 6 && g_RaceStage < 9) {
            for (i = 0; i < RIDERS; i++) {
                g_Riders[i]->now.keys = g_Riders[i]->record.keys[g_Riders[i]->time];
            }
        } else {
            r->now.keys = pad;
            r2->now.keys = pad2;
#ifdef PORT
            if (port_to_finish() && state == 0 && _may_finish(r)) {
                r->now.keys = (s16)TO_FINISH_KEYS;
            }
#endif
        }

        _race_darken(g_DrawTable[0], g_ScreenDarkness);
        _race_darken(g_ViewTables[0], r->dark);
#ifdef OVL_VS
        _race_darken(g_ViewTables[1], r2->dark);
#endif

        if (g_RaceStage == 2) {
            if (pad & 0x20) {
                if (g_DebugSwitches[1] != 0 && (hit & 1)) {
                    g_ShowTrickDebug = -(g_ShowTrickDebug == 0);
                }
                if (g_DebugSwitches[0] != 0 && (hit & 2)) {
                    g_ShowTrickNames = -(g_ShowTrickNames != -1);
                }
            }
        } else {
            s32 skip = 0;

            if (g_ScreenDarkness == 0) {
                if (g_RaceStage == 8) {
                    skip = (hit & 0x8F0) != 0;
                } else {
                    skip = ((hit | hit2) & 0x800) != 0;
                }
            }
            if (skip) {
                s32 end = r->record.finish;

                fade_at = r->time;
                if (end < fade_at + 0xFF / fade && end != fade_at) {
                    fade = 0xFF / (end - fade_at);
                }
            }
            if (r->time >= fade_at) {
                s32 v;

                if (r->time == fade_at) {
                    Music_FadeOut(4, 0xFF);
                }
                v = g_ScreenDarkness + fade;
                if (v >= 0x100) {
                    v = 0xFF;
                }
                g_ScreenDarkness = v;
                if (v == 0xFF) {
                    g_RaceEnd = 3;
                }
            }
        }

        if ((g_PadUnplugged != 0 || g_OtherPadUnplugged != 0) && state == 0 && r->camera->view != 3
            && r2->camera->view != 3) {
            resume = 0;
            state = 2;
            choice = -1;
            /* the one who still has a controller */
            who = -(g_PadUnplugged == 0);
#ifdef OVL_COMB
            if (g_PadUnplugged != 0 && g_OtherPadUnplugged != 0) {
                who = -(g_LinkState != 2);
            }
#endif
            RaceSound_Pause();
        }

        switch (state) {
        case 0:
        case 3:
            if (playing && *(s16 *)g_Camera != 3 && r2->camera->view != 3 && ((hit | hit2) & 0x800)) {
                resume = state;
                state = 2;
                choice = -1;
                who = _race_who(hit & 0x800, hit2 & 0x800);
                SoundQueue_AddEffect(0x16, 0x80);
                RaceSound_Pause();
            }
            Race_BumpRiders();
            _race_catch_up(r, r2);
            for (i = 0; i < RIDERS; i++) {
                _race_rider(g_Riders[i], i, &out[i]);
            }
            if (g_RaceClock >= 0) {
                g_RaceClock++;
            }
            break;
        case 1:
            if ((hit | hit2) & 0x800) {
                state = resume;
                RaceSound_Resume();
                who = -1;
            }
            if ((hit | hit2) & 0x100) {
                state = 2;
                who = -((hit & 0x100) != 0);
            }
            break;
        case 2:
#ifdef PORT
            port_pause_lines(g_PauseLines, lines);
#endif
            Font_SetColorMode(g_BigTextFont, 0, 0x80, 0x80, 0x80);
            Text_DrawInGrid(g_DrawTable[0]->org + 3, g_BigTextFont, g_PauseText, -1, 0xD, 0);
            if (who == -1) {
                choice = TextMenu_Run(g_DrawTable[0], PAUSE_LINES, PAUSE_COUNT, g_PauseX, g_PauseY, pad, old_pad);
            } else if (who == 0) {
#ifdef OVL_VS
                choice = TextMenu_Run(g_DrawTable[0], PAUSE_LINES, PAUSE_COUNT, g_PauseX, g_PauseY, pad2, old_pad2);
#else
                choice = TextMenu_Run(0, PAUSE_LINES, PAUSE_COUNT, g_PauseX, g_PauseY, pad2, old_pad2);
#endif
            }
#ifdef PORT
            choice = port_pause_choice(choice);
#endif
            if ((g_PadUnplugged != 0 || g_OtherPadUnplugged != 0) && choice != 3 && choice != 5) {
                choice = -1; /* no race without a controller */
            }
            switch (choice) {
            case -1:
                break;
            case 3:
                g_RaceEnd = (hit & 0x40) ? 6 : 7; /* who gives up */
                break;
            case 4:
                g_RaceEnd = 2;
                break;
            case 5:
                g_RaceEnd = 3;
                break;
            default:
                TextMenu_Reset();
                state = resume;
                choice = -1;
                who = -1;
                RaceSound_Resume();
                break;
            }
            break;
        }

        Race_MeasureSpeeds(g_RaceStage, -1);
        Rider_UpdateBoardSound(r, r->moved);
        Race_SetPlaces();
        _race_distances();

        switch (g_RaceStage) {
        case 2:
            if (r->speed * 36 / 10 * 17 / 11 < r->speeds.topSpeed >> 1) {
                if (state == resume && r->start->delay <= 0) {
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
                g_TimeLimit = Rider_PassCheckpoint(g_TimeLimit, g_RaceClock * 33);
                if (r->record.finish > 0 && r2->record.finish > 0) {
                    g_RaceEnd = 5;
                }
            }
            Race_FinalPlace(r);
            Race_FinalPlace(r2);
            for (i = 0; i < RIDERS; i++) {
                Rider *o = g_Riders[i];
                s32 n = o->checkpoint;
                s32 left;

                if (n <= 0) {
                    continue;
                }
                left = g_TimeLimit - o->record.splits[n < 4 ? n : 3];
                if (left >= 0) {
                    o->timeLeft = left;
                    if (left / 1000 == 10 && last_left / 1000 != 10) {
                        Speaker_Say(SAY_TEN);
                    }
                    late[i] = 30;
                } else {
                    if (state == resume) {
                        s32 view = o->camera->view;

                        if (view != 3 && view != 4) {
                            if (late[i] > 0) {
                                o->velocity[0] /= 2;
                                o->velocity[2] /= 2;
                            } else if (o->record.finish == 0) {
                                /* he is out; 4 = both are */
                                g_RaceEnd = i == 0 ? 6 : g_RaceEnd == 6 ? 4 : 7;
                            }
                        }
                        late[i]--;
                    }
                    o->timeLeft = 0;
                }
                if (i == RIDERS - 1) {
                    last_left = left;
                }
            }
            for (i = 0; i < 10; i++) {
                s16 *spot = &g_CourseTalk[i * 3];
                s16 say;

                if (spot[2] != 0 && r->last.piece == spot[0] && r->last2.piece != r->last.piece) {
                    say = spot[1];
                    spot[2] = 0;
#ifdef OVL_VS
                    if (say != -1) {
                        Speaker_Say(say);
                    }
#else
                    if (say == 5 || say == 0xE) {
                        r->sign = 0;
                    }
                    Speaker_Say(say);
#endif
                }
            }
            /* a background sound along part of two courses */
            if (race->course == 2
#ifdef OVL_COMB
                || race->course == 9
#endif
            ) {
                s32 at = r->now.piece;
#ifdef OVL_VS
                s16 *part = g_WindPart;
#else
                s16 *part = g_WindPieces[race->course];
#endif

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
            if (r->time >= time) {
                g_RaceEnd = 3;
            }
            break;
        case 8:
            if (r->time >= time) {
                g_RaceEnd = 3;
            }
            Font_SetColorMode(g_BigTextFont, 0, 0x80, 0x80, 0x80);
            if (r->time & 0x30) {
                Font_SetColorMode(g_BigTextFont, 0, 0x40, 0x40, 0x80);
                Hud_DrawDemoPicture(g_DrawTable[0]);
                Text_DrawInGrid(g_DrawTable[0]->org + 3, g_BigTextFont, g_PauseHintText, -1, 0xE, 0);
                Font_SetColorMode(g_BigTextFont, 0, 0x80, 0x80, 0x80);
            }
            break;
        }

        Race_DrawFrame(state, resume, -1);
        if (g_ScoreKind == 3) {
            /* through when the last trick is done */
            for (i = 0; i < RIDERS; i++) {
                Rider *o = g_Riders[i];

                if (o->trickCount == o->trickMax - 1 && o->record.finish == 0) {
                    o->record.finish = o->time;
                }
            }
        } else if (g_ScoreKind == 1 || g_ScoreKind == 2) {
            if (r->record.finish != 0 || r2->record.finish != 0) {
                g_RaceEnd = 5;
            }
        }
        if (g_LinkState == -1) {
            g_RaceEnd = 3;
            VsCounts_Clear();
        }
    }

    if (g_RaceStage == 6) {
        g_RaceEnd = 8;
    }
    Music_FadeOut(4);
    SpuSetKey(0, 0x1880FF);
    switch (g_RaceEnd) {
    case 5: /* finished */
        Race_DecideWinner(r, r2, 0);
        res = Rider_PoseAtFinish(r, r2);
        break;
    case 4: /* out of time */
    case 6:
    case 7: /* given up */
        BoardSound_Stop(0);
        Race_DecideWinner(r, r2, g_RaceEnd == 6 ? 1 : g_RaceEnd == 7 ? 2 : -1);
        Rider_PoseAtEnd(r, r2, g_MatchWinner < 0 ? 0 : g_MatchWinner == 0 ? -2 : -1);
        Race_StartFrame();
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
        Trick_Clear((u8 *)r->tricks + r->trickCount * TRICK_SIZE);
    }
    DrawSync(0);
    Heap_Free(g_PacketBuffers[0]);
    Heap_Free(g_PacketBuffers[1]);
    Music_Stop();
    SpuSetKey(0, 0x7F0000);
    if (g_RaceEnd == 5) {
        for (i = 0; i < RIDERS; i++) {
            g_Riders[i]->record.frames = g_Riders[i]->time;
        }
    }
    if (res == -1) {
        res = Run_Finished(r);
    } else if (res == -2) {
        res = Run_GivenUp(r);
    }
    Music_Stop();
    Sound_ClearPaused();
    SpuSetKey(0, 0x7F80FF);
#ifdef OVL_COMB
    if (g_LinkState == -1) {
        res = 0;
    }
#endif
    return (s16)res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_Loop);
#endif
#undef PACKETS
#undef SAY_SLOW
#undef SAY_TEN
#undef PAUSE_LINES
#undef PAUSE_COUNT
