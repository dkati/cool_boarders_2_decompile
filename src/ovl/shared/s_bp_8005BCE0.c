/* for: bp free hp omt sbc1 sbc2 tm */
#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
/* what differs between the overlays */
#if defined(OVL_FREE) || defined(OVL_HP)
#define RELEASE_POSE s_comb_800751B0
#define END_POSE s_comb_800756DC
#else
#define RELEASE_POSE s_bp_80073600
#define END_POSE s_bp_80073B2C
#endif
#ifdef OVL_FREE
#define DRAW_CROWD s_comb_80075070
#define DRAW_ARROW s_comb_8005EDC4
#define DRAW_OTHERS s_comb_8005F544
#else
#define DRAW_CROWD s_omt_800739F0
#define DRAW_ARROW s_bp_8005E700
#define DRAW_OTHERS s_bp_8005EA24
#endif
#if defined(OVL_FREE) || defined(OVL_SBC2)
#define DRAW_PANEL(mode) s_comb_8005FB48(mode, -1)
#define RIDER2 sd_comb_800A5B10[1]
#else
#define DRAW_PANEL(mode) s_bp_8005F024(mode, 0)
#define RIDER2 0
#endif
#if defined(OVL_OMT) || defined(OVL_SBC1)
#define SOUND_ON s_omt_8005F918
#else
#define SOUND_ON s_comb_80060728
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
extern s32 sd_omt_80099974;   /* what is running: 2 = the race, 6 to 9 = watching */
extern s32 sd_bp_8009D664;    /* why the loop ends, 0 = it goes on */
extern ShSet12 *sd_comb_800A5AE0;
extern u32 sd_comb_8009A398;  /* time limit */
extern u8 *sd_comb_800A4A20[2]; /* packet buffers */
extern void *sd_comb_8009FFC0;
extern u8 sd_comb_800A5D90;   /* how far faded out, 0..0xFF */
extern ShTile sd_comb_800A4A40;
extern ShPrim3 sd_comb_800A4A60;
extern s16 *sd_bp_8009FC88;
extern s32 sd_comb_800A5D24;
extern s16 sd_omt_8009AC60;
extern s32 sd_comb_800A5EAC;  /* the controller was pulled out */
extern s32 sd_comb_800A5D3C;
extern s32 sd_comb_800A5D34;
extern char sd_comb_80098104[], sd_comb_8009810C[];
extern s16 sd_comb_800980D8, sd_comb_800980DA; /* place of the pause menu */
extern u8 *sd_comb_800A5EE0[6];
extern s16 *sd_comb_800A4A34; /* 10 spots: cross section, voice, still to say */
extern s16 sd_comb_8009A298[][2];
extern s32 sd_comb_8009FFB0;  /* screen refreshes since the last frame */
extern s32 D_8005AB5C;
extern u8 *sd_comb_800A5B10[3];
extern s32 GsGetActiveBuff();
extern void ClearOTagR(u32 *ot, int n);
extern void func_8002F750();
extern void func_80015C8C();
extern void func_80015D84();
extern void func_80015F98();
extern void func_80016860();
extern void func_80017074();
extern void func_8001728C();
extern void func_8001742C();
extern s32 func_8001BCB4();
extern void func_8001E414();
extern void *func_8001F1A0();
extern s32 func_8001F378(void *ptr);
extern void s_comb_8007E048();
extern void s_comb_8007E174();
extern void s_omt_80071CD0();
extern void s_comb_80060940();
extern u32 s_comb_80075A68(void);
extern s32 s_comb_80075AFC(u32 pad);
extern void s_comb_80096D78();
extern void s_comb_800606F0();
extern void SOUND_ON(void);
extern void RELEASE_POSE();
extern void END_POSE();
extern s32 s_comb_80065F5C();
extern void DRAW_CROWD();
extern void DRAW_ARROW();
extern void DRAW_OTHERS(void);
extern void s_comb_8009624C(s32 i, s32 on, u8 r, u8 g, u8 b);
extern void s_comb_80095F24();
extern s32 s_comb_80074750();
extern void s_comb_80074230(void);
extern void s_comb_80069D40();
extern s32 s_bp_8005F5BC();
extern void s_comb_80076814();
extern void s_comb_8005D774();
extern s32 s_comb_80073AFC();
extern void s_comb_80073F68();
extern void s_comb_80074F6C();
#if defined(OVL_FREE) || defined(OVL_SBC2)
extern void s_comb_8005FB48();
#else
extern void s_bp_8005F024();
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
extern u16 sd_comb_8009FF6C;  /* the button that switches the ghost */
extern void func_8005FBF0();
#endif
#ifdef OVL_BP
extern u16 sd_comb_8009FF6C;
extern s32 sd_comb_8009FF9C;
#endif
#ifdef OVL_SBC1
extern S8005FBB0 *sd_sbc1_80090BFC;
extern s32 D_8008E620[8];
extern void func_8005F5C8();
extern s32 s_comb_800871EC();
#endif
#ifdef COUNTDOWN
extern s32 s_sbc2_80073DE4();
extern void s_comb_80064418();
extern void s_comb_8007ABC8();
#endif
#ifdef OVL_TM
extern void func_800741FC();
#endif
#ifdef OVL_SBC2
extern S8005FBB0 *sd_sbc1_80090BFC; /* the championship's courses */
extern s16 D_8008CDF4[];      /* skill of each rider, in quarters */
extern u8 D_800910BA[];       /* finishing times of the 8 riders, 0x1288 apart */
extern s32 D_800580A4;
extern s32 sd_comb_8009A4FC;
extern s32 s_comb_8007EAC8(s32 who, s16 node, s32 x, s32 z, s32 a4, s16 ang, s32 speed, s32 top, u16 air, s32 a9,
                           s32 side, s16 mirror);
extern void s_comb_8005F7EC(void);
extern void func_800603F0();
extern s32 func_800615B0();
#endif


#ifdef NON_MATCHING
/* Point the drawing at the buffers of this frame */
static void _race_buffers(void) {
    s32 buf = GsGetActiveBuff();
    s32 i;

    func_8002F750(sd_comb_800A4A20[buf]);
    for (i = 0; i < 1; i++) {
        sd_comb_800A5D0C[i] = &sd_comb_800A49E4[i][buf];
        ClearOTagR(sd_comb_800A5D0C[i]->org, 0x800);
    }
}

/* Darken the whole screen by v */
static void _race_darken(s32 v) {
    u32 *entry = sd_comb_800A5D0C[0]->org + 3;
    ShTile *pk = (ShTile *)D_80058ACC;

    sd_comb_800A4A40.r = v;
    sd_comb_800A4A40.g = v;
    sd_comb_800A4A40.b = v;
    *pk = sd_comb_800A4A40;
    addPrim(entry, pk);
    D_80058ACC = (u32 *)(pk + 1);
    s_comb_80096D78(entry, &sd_comb_800A4A60);
}

/* How close rider i is to each of the others: for each one 3 = same cross
   section, 7 = one ahead, 30 = neither; the count starts when one is close */
static void _race_distances(void) {
    s32 i, j, k, near, node, other;
    u8 *e;

    for (i = 0; i < RIDERS; i++) {
        node = I16(sd_comb_800A5B10[i], 0x94);
        for (j = 0; j < RIDERS; j++) {
            if (i == j) {
                continue;
            }
            k = i < j ? j - 1 : j;
            e = sd_comb_800A5B10[i] + 0x7FC + k * 8;
            other = I16(sd_comb_800A5B10[j], 0x94);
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
    s16 *view = *(s16 **)(r + 0x6D8);
    s32 saved = 0;
    s32 pose;

    if (i != 0) {
        saved = sd_comb_800A5D3C;
        sd_comb_800A5D3C = 0;
    }
    pose = I16(r, RO(0x4918));
    if (view[0] == 3) {
        I16(r, RO(0x4918)) = 0;
        RELEASE_POSE(r, 0);
        view[3] = -1;
    } else if (view[0] == 4 && *(s8 *)(r + RO(0x491E)) <= 0) {
        I16(r, RO(0x4918)) = 0;
        END_POSE(r, 0, -1);
    } else {
        if (view[3] != 0) {
            s_comb_80060940(r, view[1]);
            view[3] = 0;
        }
        view[1] = view[0];
        s_comb_80065F5C(r, 0, 0);
        if (I16(r, RO(0x48C0)) != 0) {
            DRAW_CROWD(r, 0x3C, r + 0x2C);
        }
    }
    if (i != 0) {
        sd_comb_800A5D3C = saved;
    }
    I16(r, RO(0x4918)) = pose;
    /* keep the angles within -0x800..0x7FF */
    I16(r, 0x1DA) = (s32)((u32)I16(r, 0x1DA) << 20) >> 20;
    I16(r, RO(0xCB0)) = (s32)((u32)I16(r, RO(0xCB0)) << 20) >> 20;
}

/* The main loop of a race. mode: 2 = the race itself, 6 = replay, 7, 8 and 9
   = replay, demo and ending pictures; these last `time` frames and the
   buttons come from the recording. Returns the next mode for the caller.
   state: 0 = racing, 1 = pause without the menu, 2 = pause menu, 3 =
   watching. */
s32 s_bp_8005BCE0(s32 mode, s32 time) {
    u8 *r = sd_comb_800A5B10[0];
    ShRace *race = sd_comb_800A5D5C;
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
    sd_omt_80099974 = mode;
    func_80015C8C(0x5CE, 0x100000, 0x21, 0);
    s_comb_8007E048(4, 0);
    sd_comb_8009A398 = I32(r, RO(0xE10)) + *(s32 *)sd_comb_800A5AE0;
#ifdef OVL_SBC2
    {
        u32 more = I32((u8 *)sd_sbc1_80090BFC + race->unk0 * 0xA8, 0x9C);
        s32 round = *(s16 *)sd_sbc1_80090BFC;

        if (sd_comb_8009A398 < ~more) {
            sd_comb_8009A398 += more;
        }
        if (round >= I16(race, 0x2A) - 1) {
            s_comb_80069D40(0x11);
        } else if (round == 0 || round == 2 || round == 8) {
            s_comb_80069D40(0xD);
        } else if (round == 1 || round == 3 || round == 6) {
            s_comb_80069D40(0xE);
        } else if (round == 4 || round == 5) {
            s_comb_80069D40(0xF);
        } else {
            s_comb_80069D40(0x10);
        }
    }
#elif defined(OVL_TM)
    s_comb_80069D40(0);
#elif defined(ENDS_BY_ITSELF)
    func_80017074(0xE, 2);
#endif
#ifdef OVL_SBC1
    func_8005F5C8(-1);
    s_comb_800871EC(1, sd_sbc1_80090BFC, D_8008E620, race->unk0);
#endif
    sd_comb_800A4A20[0] = func_8001F1A0(PACKETS);
    if (sd_comb_800A4A20[0] != 0) {
        sd_comb_800A4A20[1] = func_8001F1A0(PACKETS);
    }
    func_8001BCB4(-1, 2);
    if (time == 0) {
        sd_omt_80099974 = 2;
    }
    if (sd_omt_80099974 == 2) {
        state = 0;
#if defined(OVL_FREE) || defined(OVL_HP) || defined(ENDS_BY_ITSELF)
        s_omt_80071CD0(r, RIDER2, 4);
#endif
        for (i = 0; i < RIDERS; i++) {
            u8 *o = sd_comb_800A5B10[i];

            /* past the start: first time limit */
            I16(o, RO(0xCB6))++;
            I32(o + I16(o, RO(0xCB6)) * 4, RO(0xE10)) = 0;
        }
    } else {
#ifdef OVL_FREE
        if (sd_omt_80099974 == 6) {
            func_8005FBF0(r);
        }
#endif
        state = 3;
        if (sd_omt_80099974 != 8) {
            s_comb_80060940(r, 5);
        }
#ifndef COUNTDOWN
        s_omt_80071CD0(r, RIDER2, 3);
#endif
        fade = 0xFF / (time - fade_at);
    }
    for (i = 0; i < RIDERS; i++) {
        for (j = 2; j >= 0; j--) {
            I32(sd_comb_800A5B10[i] + j * 0x58, 0x28) = 0;
        }
    }
    resume = state;
    ((s16 *)sd_comb_8009FFC0)[1] = ((s16 *)sd_comb_8009FFC0)[0];
    playing = state != 3;
#if !defined(COUNTDOWN) && !defined(ENDS_BY_ITSELF)
    if (race->pad16 >= 0) {
        func_80017074(race->pad16, 2);
    }
#endif

    while (sd_bp_8009D664 == 0) {
        _race_buffers();
        old_pad = pad;
        pad = s_comb_80075A68();
        old_pad2 = pad2;
        pad2 = s_comb_80075AFC(pad);
        hit = (pad ^ old_pad) & pad;
        hit2 = (pad2 ^ old_pad2) & pad2;

        for (i = 0; i < RIDERS; i++) {
            u8 *o = sd_comb_800A5B10[i];
            s32 recorded = *(u16 *)(o + I32(o, RO(0xCBC)) * 2 + RO(0xE20));

            if (sd_omt_80099974 >= 6 && sd_omt_80099974 < 9) {
                I32(o, 0x28) = recorded;
            } else if (i == 0) {
                I32(o, 0x28) = pad;
            } else {
#ifdef OVL_SBC2
                /* the computer presses the buttons */
                s32 back = I32(o, RO(0xC58));
                s32 ang = I16(o, 0x1DA);
                s32 rank = (*(u8 **)(o + RO(0x4920)))[3];
                s32 good = -(D_8008CDF4[rank] / 4 >= 2);

                if (back != 0) {
                    ang = (s32)((u32)(ang + 0x800) << 20) >> 20;
                }
                if (I32(o, 0x71C) == 0 && good == 0 && I16(o, RO(0xC54)) != back) {
                    ang = (s32)((u32)(ang + 0x800) << 20) >> 20;
                }
                I32(o, 0x28) = s_comb_8007EAC8(rank, I16(o, 0x94), I32(o, 0x84), I32(o, 0x8C), I16(o, 0x72E), ang,
                                               I32(o, RO(0x48F8)), I32(o, 0x6FC), I16(o, 0x3E), good, I16(o, 0x740),
                                               *(s16 *)&sd_comb_8009A4FC);
#else
                I32(o, 0x28) = I32(o, RO(0xCC4)) != 0 ? recorded : pad;
#endif
            }
        }

        if (sd_comb_800A5D90 != 0) {
            _race_darken(sd_comb_800A5D90);
        }
        if (r[0x7AC] != 0) {
            _race_darken(r[0x7AC]);
        }

        if (sd_omt_80099974 == 2) {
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
                if (sd_omt_80099974 == 8) {
                    skip = (hit & 0x8F0) != 0;
                } else {
                    skip = ((hit | hit2) & 0x800) != 0;
                }
            }
            if (skip) {
                s32 end = I16(r, RO(0xCD2));

                fade_at = I32(r, RO(0xCBC));
                if (end < fade_at + 0xFF / fade && end != fade_at) {
                    fade = 0xFF / (end - fade_at);
                }
            }
            if (I32(r, RO(0xCBC)) >= fade_at) {
                s32 v;

                if (I32(r, RO(0xCBC)) == fade_at) {
                    func_8001742C(4, 0xFF);
                }
                v = sd_comb_800A5D90 + fade;
                if (v >= 0x100) {
                    v = 0xFF;
                }
                sd_comb_800A5D90 = v;
                if (v == 0xFF) {
                    sd_bp_8009D664 = 3;
                }
            }
        }

        if (sd_comb_800A5EAC != 0 && state == 0 && *(s16 *)sd_comb_8009FFC0 != 3
#ifdef COUNTDOWN
            && I16(*(u8 **)(r + RO(0x4920)), 0x64) < 0
#endif
        ) {
            state = 2;
            resume = 0;
            choice = -1;
            who = -1;
            s_comb_800606F0();
        }
#if defined(OVL_BP)
        if (hit & sd_comb_8009FF6C) {
            sd_comb_8009FF9C = -(sd_comb_8009FF9C == 0);
        }
#elif defined(OVL_FREE)
        if (hit & sd_comb_8009FF6C) {
            ghost = -(ghost == 0);
        }
#endif

        switch (state) {
        case 0:
        case 3:
            if (playing && *(s16 *)sd_comb_8009FFC0 != 3) {
                if ((hit & 0x800)
#ifdef COUNTDOWN
                    && I16(r, 0x768) == 0
#endif
                ) {
                    resume = state;
                    state = 2;
                    choice = -1;
                    who = -1;
                }
                if (state == 1 || state == 2) {
                    func_80016860(0x16, 0x80);
                    s_comb_800606F0();
                }
            }
#ifdef OVL_SBC2
            if (I16(*(u8 **)(r + RO(0x4920)), 0x64) < 0) {
                s_comb_8005F7EC();
            }
#endif
            for (i = 0; i < RIDERS; i++) {
                u8 *o = sd_comb_800A5B10[i];
#ifdef COUNTDOWN
                u8 *rec = *(u8 **)(o + RO(0x4920));
                s32 count = I16(rec, 0x64);

                if (count >= 0) {
                    s32 t = I16(o, 0x76A);

                    if (i != 0) {
                        sd_comb_800A5D3C = 0;
                    }
                    if (count > 60) {
                        I16(o, 0x76A) = s_sbc2_80073DE4(o, t, -1);
                    } else {
                        if (count == 60) {
                            s_comb_80064418(o, race->unk14, I16(rec, 0x58) % 2 != 0 ? -1 : 1);
                            s_comb_8007ABC8(I32(o, RO(0x4914)));
                            t = -2;
                        }
                        I16(o, 0x76A) = s_sbc2_80073DE4(o, t, 0);
                        if (I16(o, 0x76A) == 0) {
                            I16(o, 0x768) = 0;
                        }
                    }
#ifdef OVL_TM
                    if (count == 0) {
                        func_800741FC();
                    }
#endif
                    continue;
                }
                I16(o, 0x768) = 0;
                if (i == 0 && music == 0) {
                    /* off they go */
                    func_8001728C();
                    if (race->pad16 >= 0) {
                        func_80017074(race->pad16, 2);
                    }
                    music = -1;
                }
#endif
                _race_rider(o, i);
            }
#if !defined(OVL_BP) && !defined(ENDS_BY_ITSELF)
            if (sd_comb_8009FFB0 >= 0) {
                sd_comb_8009FFB0++;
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
                sd_bp_8009D664 = (hit & 0x40) ? 6 : 7;
#else
                sd_bp_8009D664 = 1;
#endif
                break;
            case 4:
                sd_bp_8009D664 = 2;
                break;
            case 5:
                sd_bp_8009D664 = 3;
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

        DRAW_PANEL(sd_omt_80099974);
        DRAW_ARROW(r, I32(r, 0x1E0));
        DRAW_OTHERS();
        _race_distances();
#ifdef OVL_SBC2
        func_800603F0(-(state != resume), 0);
#endif

        switch (sd_omt_80099974) {
        case 2:
            if (I32(r, RO(0x48F8)) * 36 / 10 * 17 / 11 < I32(r, 0x6FC) >> 1) {
                if (state == resume && I16(*(u8 **)(r + RO(0x4920)), 0x64) <= 0) {
                    slow--;
                }
            } else {
                slow = 150;
            }
            if (slow == 0) {
                s_comb_80069D40(SAY_SLOW);
                slow = 150;
            }
            if (sd_comb_8009FFB0 >= 0) {
                sd_comb_8009A398 = s_bp_8005F5BC(sd_comb_8009A398, sd_comb_8009FFB0 * 33);
            }
            for (i = 0; i < 1; i++) {
                u8 *o = sd_comb_800A5B10[i];
                s32 n = I16(o, RO(0xCB6));
                s32 left;

                if (n <= 0) {
                    continue;
                }
                left = sd_comb_8009A398 - I32(o + (n < 4 ? n : 3) * 4, RO(0xE10));
                if (left >= 0) {
                    I32(o, RO(0x808)) = left;
                    if (left / 1000 == 10 && last_left / 1000 != 10) {
                        s_comb_80069D40(SAY_TEN);
                    }
                    late[i] = 30;
                } else {
#ifdef OVL_TM
                    sd_bp_8009D664 = 5;
#endif
                    if (state == resume) {
                        u16 how = **(u16 **)(o + 0x6D8);

                        if (how != 3 && how != 4) {
                            if (late[i] > 0) {
                                I32(o, RO(0x48E8)) /= 2;
                                I32(o, RO(0x48F0)) /= 2;
                            } else {
                                sd_bp_8009D664 = 4;
                            }
#ifdef ENDS_BY_ITSELF
                            sd_bp_8009D664 = 5;
#endif
                        }
                        late[i]--;
                    }
                    I32(o, RO(0x808)) = 0;
                }
                if (i == 0) {
                    last_left = left;
                }
            }
            for (i = 0; i < 10; i++) {
                s16 *spot = &sd_comb_800A4A34[i * 3];
                s16 say;

                if (spot[2] != 0 && I16(r, 0x94) == spot[0] && I16(r, 0xEC) != I16(r, 0x94)) {
                    say = spot[1];
                    spot[2] = 0;
#if defined(OVL_BP)
                    if (say != 4) {
                        s_comb_80069D40(say);
                    }
#elif defined(OVL_SBC2)
                    if (say != -1) {
                        s_comb_80069D40(say);
                    }
#elif defined(OVL_FREE)
                    if (say == 4 || say == 0xD) {
                        I32(r, 0x7D4) = 0;
                    }
                    s_comb_80069D40(say);
#else
                    if (say == -1) {
                        I32(r, 0x7D4) = 0;
                    }
                    s_comb_80069D40(say);
#endif
                }
            }
            /* a background sound along part of two courses */
            if (race->unk14 == 2 || race->unk14 == 9) {
                s32 at = I16(r, 0x3C);
                s16 *part = sd_comb_8009A298[race->unk14];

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
            func_80015D84(0x100000, state == resume ? wind : 0);
            break;
        case 6:
        case 7:
        case 9:
            if (I32(r, RO(0xCBC)) >= time) {
                sd_bp_8009D664 = 3;
            }
            break;
        case 8:
            if (I32(r, RO(0xCBC)) >= time) {
                sd_bp_8009D664 = 3;
            }
            s_comb_8009624C(sd_comb_800A5D34, 0, 0x40, 0x40, 0x80);
            s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
            if (I32(r, RO(0xCBC)) & 0x30) {
                s_comb_8009624C(sd_comb_800A5D34, 0, 0x40, 0x40, 0x80);
                s_comb_80076814(sd_comb_800A5D0C[0]);
                s_comb_80095F24(sd_comb_800A5D0C[0]->org + 3, sd_comb_800A5D34, sd_comb_8009810C, -1, 0xE, 0);
                s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
            }
            break;
        }

#ifdef OVL_FREE
        s_comb_8005D774(state, resume, sd_omt_80099974 != 8 ? ghost : 0);
#else
        s_comb_8005D774(state, resume, -1);
#endif
#ifdef ENDS_BY_ITSELF
        if (resume == 0 && I32(r, 0x7D8) >= 0) {
            sd_bp_8009D664 = 5;
        }
        if (faded == 0 && resume == 0 && I32(r, RO(0x88C)) == -1) {
            func_8001742C(0x20);
            faded = -1;
        }
#endif
#if defined(OVL_BP) || defined(OVL_HP) || defined(ENDS_BY_ITSELF)
        if (I16(*(u8 **)(r + RO(0x4920)), 0x66) == 0) {
            sd_bp_8009D664 = 5;
        }
#endif
        if (D_8005AB5C == -1) {
            sd_bp_8009D664 = 3;
            func_8001E414();
        }
    }

    if (sd_omt_80099974 == 6) {
        sd_bp_8009D664 = 8;
    }
    func_8001742C(4);
    SpuSetKey(0, 0x1880FF);
    switch (sd_bp_8009D664) {
    case 5: /* finished */
        I16(r, RO(0xCD2)) = I32(r, RO(0xCBC));
#if defined(OVL_FREE)
        {
            s32 place = 1;

            for (i = 1; i < RIDERS; i++) {
                if (I16(sd_comb_800A5B10[i], RO(0xCB6)) >= 4) {
                    place++;
                }
            }
            I16(r, RO(0x491C)) = place;
        }
#elif defined(OVL_SBC2)
        {
            u8 *rec = *(u8 **)(r + RO(0x4920));
            s32 mine = I16(rec, 0x66);
            s32 place = 1;

            for (i = 1; i < 8; i++) {
                s32 t = I16(D_800910BA, i * 0x1288);

                if (t > 0 && t < mine) {
                    place++;
                }
            }
            I16(r, RO(0x491C)) = place;
            I16(rec, 0x58) = place;
        }
#endif
        res = s_comb_80073AFC(r, RIDER2);
        break;
    case 4: /* out of time */
    case 6:
    case 7: /* given up */
        s_comb_8007E174(0);
#if defined(OVL_FREE)
        s_comb_80073F68(r, RIDER2, sd_bp_8009D664 == 6 ? -1 : sd_bp_8009D664 == 7 ? -2 : 0);
#elif defined(OVL_SBC2)
        s_comb_80073F68(r, RIDER2, sd_bp_8009D664 == 7 ? -2 : 0);
#else
        s_comb_80073F68(r, 0, 0);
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
    if (sd_omt_80099974 == 2) {
        s_comb_80074F6C(*(u8 **)(r + RO(0x850)) + I16(r, RO(0x88A)) * 0x34);
    }
    DrawSync(0);
    func_8001F378(sd_comb_800A4A20[0]);
    func_8001F378(sd_comb_800A4A20[1]);
    func_8001728C();
    SpuSetKey(0, 0x7F0000);
#ifdef OVL_FREE
    I16(sd_comb_800A5D5C, 0x20) = ghost;
#endif
    if (sd_bp_8009D664 == 5) {
        for (i = 0; i < RIDERS; i++) {
            I16(sd_comb_800A5B10[i], RO(0xCD4)) = I32(sd_comb_800A5B10[i], RO(0xCBC));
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
    if (res != 0 && sd_bp_8009D664 != 1) {
        res = s_sbc1_8005FBB0(I32(r, RO(0xE14)) - I32(r, RO(0xE10)));
    }
#else
    res = func_800615B0(D_800580A4, board_a, board_b);
#endif
    func_8001728C();
    func_80015F98();
    SpuSetKey(0, 0x7F80FF);
    return (s16)res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005BCE0);
#endif
#undef I16
#undef I32
#undef RELEASE_POSE
#undef END_POSE
#undef DRAW_CROWD
#undef DRAW_ARROW
#undef DRAW_OTHERS
#undef DRAW_PANEL
#undef RIDER2
#undef SOUND_ON
#undef COUNTDOWN
#undef ENDS_BY_ITSELF
#undef SAY_SLOW
#undef SAY_TEN
#undef PACKETS
