#define OVL_HP
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/hp/nonmatchings/hp"

extern void State_FreeFiles(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_hp_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_hp_entry);
#endif

#include "ovl/shared/State_FreeFiles.c"

#include "ovl/shared/Race_SetUp.c"

#include "ovl/shared/Race_Alloc.c"

#include "ovl/shared/Race_Free2.c"

#include "ovl/shared/Race_StartFrame.c"

#include "ovl/shared/TimeLimit_Change.c"

#include "ovl/shared/RaceClock_Start.c"

#include "ovl/shared/RaceClock_Step.c"

#include "ovl/shared/Race_SetFrameRate.c"

#include "ovl/shared/Screen_Fade.c"

#include "ovl/shared/Screen_FadeLate.c"

#include "ovl/shared/Screen_SetLayout.c"

#include "ovl/shared/Race_Loop.c"

#include "ovl/shared/Race_DrawFrame.c"

#include "ovl/shared/Rider_DrawView.c"

#include "ovl/shared/Screen_DrawBox.c"

#include "ovl/shared/Course_HidesSky.c"

#include "ovl/shared/Course_Draw.c"

#include "ovl/shared/Course_DrawPiece.c"

#include "ovl/shared/Rider_Draw2.c"

#include "ovl/shared/Scenery_Move.c"

#include "ovl/shared/Flyer_Update.c"

#include "ovl/shared/Course_IsInFront.c"

#include "ovl/shared/Rider_RefreshParts2.c"

#include "ovl/shared/Rider_UpdateBoardSound2.c"

#include "ovl/shared/Hud_Draw.c"

#include "ovl/shared/Hud_DrawSigns__hp.c"

#include "ovl/shared/Race_SetPlaces2.c"

#include "ovl/shared/Race_BumpRiders2.c"

#include "ovl/shared/Race_MeasureSpeeds2.c"

#include "ovl/shared/Race_TotalPoints.c"

#include "ovl/shared/Rider_Restart2.c"

#include "ovl/shared/Figure_PlaceAt.c"

#include "ovl/shared/Rider_PassCheckpoint2.c"

#include "ovl/shared/Run_Finished__omt.c"

#include "ovl/shared/Run_NotFinished__bp.c"

#include "ovl/shared/RaceSound_Pause.c"

#include "ovl/shared/RaceSound_Resume.c"

#include "ovl/shared/Rider_SetName.c"

#include "ovl/shared/Camera_Clear.c"

#include "ovl/shared/Camera_NextView2.c"

#include "ovl/shared/Camera_SetView.c"

#include "ovl/shared/Camera_AddPoint.c"

#include "ovl/shared/Camera_Smooth.c"

#include "ovl/shared/Camera_FollowClose2.c"

#include "ovl/shared/Camera_FollowFar2.c"

#include "ovl/shared/Camera_FollowSteering2.c"

#include "ovl/shared/Camera_SetOffset.c"

#include "ovl/shared/Camera_SetOffsetCopy.c"

#include "ovl/shared/Camera_LookAt.c"

#include "ovl/shared/Camera_LookDown.c"

#include "ovl/shared/Camera_MoveAtStart2.c"

#include "ovl/shared/Camera_Move.c"

#include "ovl/shared/Rider_AddGravity2.c"

#include "ovl/shared/Rider_LimitSpeed2.c"

#include "ovl/shared/Rider_TurnSpeed2.c"

#include "ovl/shared/Rider_GetSlope2.c"

#include "ovl/shared/Rider_JumpUp2.c"

#include "ovl/shared/Rider_Push2.c"

#include "ovl/shared/Rider_PushCopy2.c"

#include "ovl/shared/Race_Run.c"

#include "ovl/shared/Race_Start2.c"

#include "ovl/shared/Course_Load2.c"

#include "ovl/shared/Course_AllocParts2__hp.c"

#include "ovl/shared/Course_FreeParts.c"

#include "ovl/shared/Race_ClearFlags.c"

#include "ovl/shared/Lights_Set.c"

#include "ovl/shared/DrawTable_Init.c"

#include "ovl/shared/Camera_Init.c"

#include "ovl/shared/Course_SetUpParts.c"

#include "ovl/shared/Rider_PutAtStart.c"

#include "ovl/shared/Rider_FillStart2.c"

#include "ovl/shared/Rider_ClearState2.c"

#include "ovl/shared/Rider_Init2.c"

#include "ovl/shared/Figure_Init__comb.c"

#include "ovl/shared/Figure_Start.c"

#include "ovl/shared/Figure_TakeRoot.c"

#include "ovl/shared/Rider_MirrorPictures.c"

#include "ovl/shared/RaceSound_Load.c"

#include "ovl/shared/RaceSound_LoadFiles.c"

#include "ovl/shared/Figure_Play.c"

/* The judging of the half-pipe. One record (0x10 bytes) is made for each jump
   (g_JudgedJump) and added to the sums of the run (g_JudgedRun). */
typedef struct {
    s16 air;     /* points of jumps without spin and flip */
    s16 spin;
    s16 flip;
    s16 height;
    s16 landing; /* 0 to 100, lost for repeated tricks in the sums */
    u8 plain, turned;                              /* number of such jumps */
    u8 plain_again, spin_again, flip_again, both_again; /* same kind as before */
} HpJudge;

extern s16 g_PipeWall;          /* which wall of the pipe */
extern u16 g_PipeJumps;          /* jumps of this run */
extern u8 g_JudgedJump[], g_JudgedRun[];
extern void Judges_Clear();

#ifdef NON_MATCHING
/* Clear the judging of the half-pipe */
void Race_ClearEvent(s32 demo) {
    g_PipeWall = 0;
    if (demo == 0) {
        g_PipeJumps = 0;
        Judges_Clear(g_JudgedJump);
        Judges_Clear(g_JudgedRun);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_ClearEvent);
#endif

#include "ovl/shared/Board_SetSpeeds.c"

#include "ovl/shared/Rider_Move.c"

#include "ovl/shared/Rider_SaveState2.c"

#include "ovl/shared/Rider_LoadState2.c"

#include "ovl/shared/Rider_SetMatricesTilted.c"

#include "ovl/shared/Rider_PutOnGround.c"

#include "ovl/shared/Voices_AreSilent.c"

#include "ovl/shared/Speaker_Say.c"

#include "ovl/shared/Rider_Cry.c"

extern s32 g_PipeGrabPoints[]; /* points of each grab (14) */
extern u16 g_PipeSpeedPoints[]; /* points of the speed, per 10%, then per 5% */
extern u16 g_PipeLandingPoints[]; /* points of the landing angle */
extern void Judges_RecordJump();
extern void Judges_RecordLanding();
extern void Trick_LosePoints();
extern s32 Trick_AddUp();

#ifdef NON_MATCHING
/* Points of a jump for the judges, into v: landing angle, the grab of each of
   the two hands (the second counts 1.5x), height, speed against the top
   speed, spin and flip. Then this jump's record and the sum. */
s32 Trick_CountPoints2(Rider *r, u8 *v) {
    s32 d, i, k, s, pct, n;

    d = *(s32 *)(v + TRICK_FROM_Z);
    if (d < 0) {
        d = -d;
    }
    if (d > 0x400) {
        d = 0x800 - d;
    }
    v[TRICK_LANDING] = g_PipeLandingPoints[d >> 7];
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
            s = g_PipeGrabPoints[k];
            v[TRICK_GRABS + i] = i != 0 ? s + s / 2 : s;
        }
    }
    v[TRICK_HOLD] = v[TRICK_GRABS] != 0 ? r->trickHeld + 20 : 0;
    *(s16 *)(v + TRICK_LENGTH) = *(u32 *)(v + TRICK_FROM_X) >> 8;
    pct = *(s32 *)(v + TRICK_TAKEOFF) * 100 / r->speeds.topSpeed;
    if (pct < 50) {
        k = pct / 10;
    } else {
        if (pct >= 99) {
            pct = 100;
        }
        k = (pct - 50) / 5 + 5;
    }
    v[TRICK_SPEED] = g_PipeSpeedPoints[k];
    s = r->halfTurns; /* half turns; the first one is free */
    *(s16 *)(v + TRICK_HALF_TURNS) = s;
    if (s != 0) {
        s = s < 0 ? s + 1 : s - 1;
    }
    n = s < 0 ? -s : s;
    if (n < 5) {
        *(s16 *)(v + TRICK_SPIN) = n * 100;
    } else if (n < 8) {
        *(s16 *)(v + TRICK_SPIN) = (n - 4) * 50 + 400;
    } else {
        *(s16 *)(v + TRICK_SPIN) = (n - 7) * 30 + 550;
    }
    /* backwards into the jump or out of it, by the wall */
    if (*(s16 *)(v + TRICK_LIP) == 0) {
        v[TRICK_BACKSIDE] = r->startSwitched == 0 ? 30 : 0;
        v[TRICK_ALLEYOOP] = s < 0 ? 30 : 0;
    } else {
        v[TRICK_BACKSIDE] = r->startSwitched != 0 ? 30 : 0;
        v[TRICK_ALLEYOOP] = s > 0 ? 30 : 0;
    }
    s = r->flips;
    *(s16 *)(v + TRICK_FLIPS) = s;
    *(s16 *)(v + TRICK_FLIP) = (s >= 0 ? s : -s) * 25 * 16;
    if (r->halfTurns != 0 && r->flips != 0) {
        *(s16 *)(v + TRICK_BOTH) = *(s16 *)(v + TRICK_WOUND_UP) != 0 ? 100 : 50;
    }
    if (v[TRICK_FAKIE] == 0 && *(s16 *)(v + TRICK_SPIN) == 0 && r->switched != 0) {
        v[TRICK_TO_FAKIE] = 40;
    }
    Judges_RecordJump(v, g_JudgedJump, (u8 *)r->tricks + (r->trickCount - 1) * TRICK_SIZE);
    Judges_RecordLanding(v, g_JudgedJump, r->fall == 0 ? -1 : 0);
    if (r->fall != 0) {
        Trick_LosePoints(v);
    }
    return Trick_AddUp(v);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Trick_CountPoints2);
#endif

#include "ovl/shared/Trick_LosePoints.c"

#include "ovl/shared/Trick_AddUp.c"

#include "ovl/shared/Trick_ReadButtons2.c"

#include "ovl/shared/Rider_WindSpins.c"

#include "ovl/shared/Rider_WindSpin.c"

#include "ovl/shared/Camera_ClearSlopes.c"

extern s16 g_VoiceOfFlip[]; /* voices: flip, by its side and that of the spin */
extern s16 g_VoiceOfSpin[]; /* voices: number of half turns */
extern s16 g_VoiceOfGrab[]; /* voices: grabs */
extern s16 g_VoiceOfCheer[]; /* voices: two cheers */
extern void Speech_Say();
extern int rand();

#ifdef NON_MATCHING
/* The voice names the jump t: flip and half turns, then one grab or two.
   For the biggest jumps and for flips forwards it only cheers. */
void Trick_SayName(ShTrick *t) {
    s32 spin = t->halfTurns;
    s32 flip = t->flips;
    s32 grab, n;

    if (flip > 0 || (spin < 0 ? -spin : spin) > 8) {
        Speech_Say(g_VoiceOfCheer[rand() % 2]);
        return;
    }
    if (t->alleyoop != 0) {
        Speech_Say(0x1F);
    }
    if (flip != 0) {
        n = flip < 0;
        if (spin != 0) {
            n += spin < 0 ? 4 : 2;
        }
        Speech_Say(g_VoiceOfFlip[n]);
    }
    if (spin != 0) {
        n = (spin < 0 ? -spin : spin) - 1;
        if (n >= 8) {
            n = 7;
        }
        if (n > 0) {
            Speech_Say(g_VoiceOfSpin[n]);
        }
    }
    grab = t->grab1;
#ifdef PORT /* the new grabs have no voice: the announcer says the rest */
    if (grab >= GAME_GRABS) {
        grab = -1;
    }
#endif
    if (grab >= 0) {
        Speech_Say(grab == 5 && t->backside != 0 ? 7 : g_VoiceOfGrab[grab]);
    }
    grab = t->grab2;
#ifdef PORT
    if (grab >= GAME_GRABS) {
        grab = -1;
    }
#endif
    if (grab >= 0) {
        Speech_Say(0x37); /* "to" */
        Speech_Say(grab == 5 && t->backside != 0 ? 7 : g_VoiceOfGrab[grab]);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Trick_SayName);
#endif

#ifdef NON_MATCHING
/* The record of a jump from its points v. A jump of the same kind as the one
   before (prev) is counted, with the same two grabs it gives only 80%. */
void Judges_RecordJump(u8 *v, HpJudge *j, u8 *prev) {
    s32 spin = *(s16 *)(v + TRICK_SPIN);
    s32 flip = *(s16 *)(v + TRICK_FLIP);
    s32 spin0 = *(s16 *)(prev + TRICK_SPIN);
    s32 flip0 = *(s16 *)(prev + TRICK_FLIP);

#ifdef PORT /* a Rodeo counts as a flip, a Cork as a spin, also when the judges compare it with the jump before */
    if ((v[TRICK_PORT_AIR] & 3) == PORT_RODEO) {
        flip += port_air_points(v[TRICK_PORT_AIR], *(s16 *)(v + TRICK_PORT_COUNT));
    } else {
        spin += port_air_points(v[TRICK_PORT_AIR], *(s16 *)(v + TRICK_PORT_COUNT));
    }
    if ((prev[TRICK_PORT_AIR] & 3) == PORT_RODEO) {
        flip0 += port_air_points(prev[TRICK_PORT_AIR], *(s16 *)(prev + TRICK_PORT_COUNT));
    } else {
        spin0 += port_air_points(prev[TRICK_PORT_AIR], *(s16 *)(prev + TRICK_PORT_COUNT));
    }
#endif
    Judges_Clear(j);
    if (spin == 0 && flip == 0) {
        j->plain = 1;
        j->air = v[TRICK_GRABS] + v[TRICK_GRABS + 1] + v[TRICK_HOLD] + v[TRICK_FAKIE] + v[TRICK_TO_FAKIE];
        if (spin0 == 0 && flip0 == 0) {
            j->plain_again = 1;
        }
    } else {
        j->turned = 1;
        j->spin = spin + v[TRICK_ALLEYOOP] + v[TRICK_FAKIE] + v[TRICK_BACKSIDE] + v[TRICK_GRABS] + v[TRICK_GRABS + 1] + v[TRICK_HOLD];
        j->flip = flip + *(s16 *)(v + TRICK_BOTH);
        if (flip == 0) {
            if (spin0 != 0 && flip0 == 0) {
                j->spin_again = 1;
            }
        } else if (spin == 0) {
            if (spin0 == 0 && flip0 != 0) {
                j->flip_again = 1;
            }
        } else if (spin0 != 0 && flip0 != 0) {
            j->both_again = 1;
        }
    }
    if (*(s16 *)(v + TRICK_GRAB1) >= 0 && *(s32 *)(v + TRICK_GRAB1) == *(s32 *)(prev + TRICK_GRAB1)) {
        j->air = j->air * 80 / 100;
        j->spin = j->spin * 80 / 100;
        j->flip = j->flip * 80 / 100;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_RecordJump);
#endif

typedef struct {
    struct {
        s32 angle, lost, pad[2];
    } e[5];
} HpAngles;
typedef struct {
    struct {
        s16 points, part;
        s32 pad;
    } e[4];
} HpRisks;
extern HpAngles g_LandingAngles;
extern HpRisks g_LandingRisks;

#ifdef NON_MATCHING
/* The landing of a jump: the steeper the angle and the fewer points of tricks,
   the more is lost. ok: -1 for a good landing (which also gives the height) */
void Judges_RecordLanding(u8 *v, HpJudge *j, s32 ok) {
    HpAngles angles = g_LandingAngles;
    HpRisks risks = g_LandingRisks;
    s32 a, i, lost, sum;

    if (ok == -1) {
        j->height = *(u16 *)(v + TRICK_LENGTH) + v[TRICK_SPEED];
    }
    a = *(s32 *)(v + TRICK_FROM_Z);
    if (a < 0) {
        a = -a;
    }
    if (a > 0x400) {
        a = 0x800 - a;
    }
    lost = 10;
    for (i = 0; i < 5; i++) {
        if (angles.e[i].angle >= a) {
            lost = angles.e[i].lost;
            break;
        }
    }
    if (ok == 0) {
        lost = 10;
    }
    sum = v[TRICK_GRABS] + v[TRICK_GRABS + 1] + v[TRICK_HOLD] + *(s16 *)(v + TRICK_SPIN) + *(s16 *)(v + TRICK_FLIP) + *(s16 *)(v + TRICK_BOTH);
    for (i = 0; i < 4; i++) {
        if (risks.e[i].points >= sum) {
            break;
        }
    }
    lost = lost * (i < 4 ? risks.e[i].part : 6) / 10;
    if (lost < 0) {
        lost = 0;
    }
    j->landing = lost > 100 ? 100 : lost;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_RecordLanding);
#endif

#ifdef NON_MATCHING
/* Add a jump's record to the sums */
void Judges_AddJump(HpJudge *j, HpJudge *sum) {
    sum->air += j->air;
    sum->spin += j->spin;
    sum->flip += j->flip;
    sum->height += j->height;
    sum->landing += j->landing;
    sum->plain += j->plain;
    sum->turned += j->turned;
    sum->plain_again += j->plain_again;
    sum->spin_again += j->spin_again;
    sum->flip_again += j->flip_again;
    sum->both_again += j->both_again;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_AddJump);
#endif

#ifdef NON_MATCHING
void Judges_Clear(HpJudge *j) {
    j->air = 0;
    j->spin = 0;
    j->flip = 0;
    j->height = 0;
    j->landing = 0;
    j->plain = 0;
    j->turned = 0;
    j->plain_again = 0;
    j->spin_again = 0;
    j->flip_again = 0;
    j->both_again = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_Clear);
#endif

extern u32 *Judges_DrawMarks(u32 *ot, u32 *p, s16 a, s16 b, s16 c, s16 d, s16 e, s16 total, s32 x, s32 y, s16 go);

#ifdef NON_MATCHING
#define HP_MOST(v, max) ((v) > (max) ? (max) : (v))
#define HP_LEAST0(v) ((v) < 0 ? 0 : (v))

/* The marks of the five judges, 0 to 100 each; returns the sum */
static s32 _hp_marks(s32 *mark) {
    HpJudge *sum = (HpJudge *)g_JudgedRun;
    s32 n;

    n = sum->air / 20;
    mark[0] = HP_MOST(n, 100);
    sum->spin = HP_MOST(sum->spin, 7000);
    n = sum->height / 8;
    mark[1] = HP_MOST(n, 100);
    n = (s16)g_PipeJumps * 10;
    n = HP_MOST(n, 100) - sum->landing;
    mark[2] = HP_LEAST0(n);
    n = (sum->spin + sum->flip) / 95;
    mark[3] = HP_MOST(n, 100);
    n = (mark[0] + mark[1] + mark[2] + mark[3]) / 4;
    n = HP_MOST(n, 100) - (sum->plain_again + sum->spin_again + sum->flip_again + sum->both_again) * 3;
    mark[4] = HP_LEAST0(n);
    return mark[0] + mark[1] + mark[2] + mark[3] + mark[4];
}

/* Draw the marks one after the other (hold: -1 starts again from the first)
   and return their sum */
s32 Judges_ShowMarks(s32 unused, s32 hold) {
    s32 mark[5];
    s32 total = _hp_marks(mark);

    g_NextPrim = Judges_DrawMarks(g_DrawTable[0]->org + 3, g_NextPrim, mark[0], mark[1], mark[2], mark[3], mark[4],
                               total, 60, 50, hold >= 0);
    return total;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_ShowMarks);
#endif

#ifdef NON_MATCHING
/* The sum of the marks, for the records */
s32 Judges_TotalMarks(void) {
    s32 mark[5];

    return _hp_marks(mark);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_TotalMarks);
#endif

#include "ovl/shared/Shadow_Init.c"

#include "ovl/shared/Rider_DrawSpeed.c"

#include "ovl/shared/Hud_DrawLongTimeLeft.c"

#include "ovl/shared/Hud_DrawReplaySign.c"

#include "ovl/shared/Hud_DrawFakieSign.c"

#include "ovl/shared/Shadow_Draw.c"

#include "ovl/shared/Rider_DrawArrow2.c"

#include "ovl/shared/Hud_DrawJumpPoints.c"

#include "ovl/shared/Hud_DrawTrickDebug.c"

#include "ovl/shared/Hud_DrawTrickName.c"

#include "ovl/shared/Trick_GetName__hp.c"

#include "ovl/shared/Hud_DrawStartSign.c"

#include "ovl/shared/Hud_DrawBigWords.c"

#include "ovl/shared/Hud_DrawCheckpoint.c"

#include "ovl/shared/Hud_DrawEndMenu.c"

#include "ovl/shared/Hud_DrawCourseSign.c"

#include "ovl/shared/Hud_DrawPlace.c"

#include "ovl/shared/Rider_IsOnScreen2.c"

#include "ovl/shared/Hud_BlinkRiderMark.c"

#include "ovl/shared/Hud_DrawScore3.c"

#include "ovl/shared/Hud_DrawFalls.c"

#include "ovl/shared/Hud_DrawTurns.c"

#include "ovl/shared/Rails_SetUp.c"

#include "ovl/shared/Rider_Grind2.c"

#include "ovl/shared/Rail_FindPart.c"

#include "ovl/shared/Rider_MoveOnGround2.c"

#include "ovl/shared/Ground_Height.c"

#include "ovl/shared/Ground_FindFace.c"

#include "ovl/shared/Rider_HitCourseEdge.c"

#include "ovl/shared/Wall_FindEdge.c"

#include "ovl/shared/Rider_FindGround.c"

#include "ovl/shared/Ground_Find.c"

#include "ovl/shared/Ground_NearestPoint.c"

#include "ovl/shared/Ground_Reflect.c"

#include "ovl/shared/Ground_Slope.c"

#include "ovl/shared/Ground_SlopeTowards.c"

#include "ovl/shared/Rider_CheckGround2.c"

#include "ovl/shared/Rail_PointBeside.c"

#include "ovl/shared/Rail_Slide.c"

#include "ovl/shared/Walls_Set.c"

#include "ovl/shared/Walls_Init.c"

#include "ovl/shared/Rider_HitWalls.c"

#include "ovl/shared/Rider_CrossLines.c"

#include "ovl/shared/Rider_HitPost2.c"

#include "ovl/shared/Walls_ClearSeenPosts.c"

#include "ovl/shared/Line_CrossLine.c"

#include "ovl/shared/Lines_Cross.c"

#include "ovl/shared/Lines_Cross16.c"

#include "ovl/shared/Rider_Bounce__hp.c"

#include "ovl/shared/Rider_SlideAlong__hp.c"

#include "ovl/shared/Race_ShowStart.c"

#include "ovl/shared/Rider_SetPose.c"

#include "ovl/shared/Rider_PoseAtFinish.c"

#include "ovl/shared/Rider_PoseAtEnd.c"

#include "ovl/shared/TextMenu_Reset.c"

#include "ovl/shared/TextMenu_DrawBar.c"

#include "ovl/shared/TextMenu_Ask.c"

#include "ovl/shared/TextMenu_Run.c"

#include "ovl/shared/RespawnSpots_Select.c"

#include "ovl/shared/RespawnSpots_Mirror.c"

#include "ovl/shared/RunRecord_Start2.c"

#include "ovl/shared/Trick_Clear.c"

#include "ovl/shared/RunRecord_Save2.c"

#include "ovl/shared/RunRecord_Load2.c"

#include "ovl/shared/Rider_LeaveCourse2.c"

#include "ovl/shared/Rider_OffCourse.c"

#include "ovl/shared/Rider_PutBack.c"

#include "ovl/shared/Rider_WaitToPush2.c"

#include "ovl/shared/RacePads_Clear.c"

#include "ovl/shared/RacePads_Read.c"

#include "ovl/shared/RacePads_Swap.c"

#include "ovl/shared/Hud_SetPictures.c"

#include "ovl/shared/Hud_SetPicture.c"

#include "ovl/shared/Hud_AllocPictures.c"

#include "ovl/shared/Hud_FreePictures.c"

#include "ovl/shared/Hud_DrawPlaceLabel.c"

#include "ovl/shared/Hud_DrawSpeedUnit.c"

#include "ovl/shared/Hud_DrawRiderMark.c"

#include "ovl/shared/Hud_DrawScoreLabels3.c"

#include "ovl/shared/Hud_DrawBestLabels.c"

#include "ovl/shared/Hud_DrawFakiePicture.c"

#include "ovl/shared/Hud_DrawReplayPicture.c"

#include "ovl/shared/Hud_DrawDemoPicture.c"

#include "ovl/shared/Hud_SetFonts.c"

#include "ovl/shared/Hud_SetDigits.c"

#include "ovl/shared/Hud_SetPlaceDigits.c"

#include "ovl/shared/Font_Add.c"

#include "ovl/shared/Hud_AllocDigits.c"

#include "ovl/shared/Hud_FreeDigits.c"

#include "ovl/shared/Hud_DrawNumber.c"

#include "ovl/shared/Hud_DrawSpeedNumber.c"

#include "ovl/shared/Text_DrawNumber.c"

#include "ovl/shared/Hud_DrawPlaceDigit.c"

#include "ovl/shared/Hud_DrawClock.c"

#include "ovl/shared/Text_DrawTime.c"

#include "ovl/shared/Hud_DrawPoints.c"

#include "ovl/shared/Hud_DrawBest.c"

#include "ovl/shared/Hud_DrawFallCount.c"

void Race_ClearSpare(s32 demo) {
}

#include "ovl/shared/BigText_DrawInGrid.c"

#include "ovl/shared/BigText_DrawLetters.c"

#include "ovl/shared/BigText_DrawLetter.c"

#include "ovl/shared/Sky_Create.c"

#include "ovl/shared/Sky_Draw.c"

#include "ovl/shared/Sky_Free.c"

#include "ovl/shared/Snowfall_Create.c"

#include "ovl/shared/Snowfall_Draw.c"

#include "ovl/shared/Snowfall_Free.c"

#include "ovl/shared/SnowSpray_Create.c"

#include "ovl/shared/SnowSpray_Add.c"

#include "ovl/shared/SnowSpray_Draw.c"

#include "ovl/shared/SnowSpray_Clear.c"

#include "ovl/shared/SnowSpray_Free.c"

#include "ovl/shared/StartSign_Draw.c"

#include "ovl/shared/StartSign_DrawTurned.c"

#include "ovl/shared/StartSign_DrawPieces.c"

#include "ovl/shared/CourseSign_Draw.c"

#include "ovl/shared/JumpPoints_Draw.c"

#include "ovl/shared/Draw_TurnedCell.c"

#include "ovl/shared/JumpPoints_DrawNumber.c"

#include "ovl/shared/JumpPoints_DrawScaled.c"

#include "ovl/shared/JumpPoints_DrawGrowing.c"

#include "ovl/shared/BigWords_Draw.c"

#include "ovl/shared/BigWords_DrawCell.c"

#include "ovl/shared/Checkpoint_Draw.c"

#include "ovl/shared/Checkpoint_DrawGap.c"

#include "ovl/shared/Course_Progress.c"

#include "ovl/shared/Course_Progress5.c"

#include "ovl/shared/Course_Progress6.c"

#include "ovl/shared/Course_Progress8.c"

#include "ovl/shared/Course_Progress9.c"

#include "ovl/shared/BoardSound_Start.c"

#include "ovl/shared/BoardSound_Stop.c"

#include "ovl/shared/BoardSound_Update.c"

#include "ovl/shared/FadeSound_Start.c"

#include "ovl/shared/FadeSound_Update.c"

#include "ovl/shared/FadeSound_Stop.c"

#include "ovl/shared/RacePads_SetLayout.c"

#include "ovl/shared/Track_Set.c"

#include "ovl/shared/Computer_PressButtons.c"

#include "ovl/shared/Track_Point.c"

#include "ovl/shared/Track_Direction.c"

#include "ovl/shared/Waterfall_Draw.c"

#include "ovl/shared/Waterfall_SetUp.c"

#include "ovl/shared/Course_Mirror.c"

#include "ovl/shared/Model_Mirror.c"

#include "ovl/shared/Course_MirrorPieces.c"

#include "ovl/shared/Course_MirrorWalls.c"

#include "ovl/shared/Scenery_ScrollStrip.c"

#include "ovl/shared/StartLights_Save.c"

#include "ovl/shared/StartLights_ShowReady.c"

#include "ovl/shared/StartLights_ShowGo.c"

#include "ovl/shared/Flyer_SetUp.c"

#include "ovl/shared/Flyer_Draw.c"

#include "ovl/shared/Scenery_ScrollDown.c"

#include "ovl/shared/Scenery_ScrollLeft.c"

#include "ovl/shared/Scenery_NextPicture.c"

#include "ovl/shared/TrackCamera_Start.c"

#include "ovl/shared/TrackCamera_Move.c"

extern s16 g_MarksFrame; /* frames since the marks began */
extern s16 g_MarksShown; /* lines that had their sound */
extern void Sound_PlayEffect();

#ifdef NON_MATCHING
#include "ovl/shared/panel_sprite.h"

u32 *Judges_DrawMark(u32 *ot, u32 *p, s32 row, s16 mark, s32 x, s32 y);
u32 *Judges_DrawTotal(u32 *ot, u32 *p, s16 total, s32 x, s32 y);

/* The marks at (x, y): a new line every 18 frames, then the total, each with a
   sound. go == 0 starts again. */
u32 *Judges_DrawMarks(u32 *ot, u32 *p, s16 a, s16 b, s16 c, s16 d, s16 e, s16 total, s32 x, s32 y, s16 go) {
    s16 mark[5];
    s32 i;

    mark[0] = a;
    mark[1] = b;
    mark[2] = c;
    mark[3] = d;
    mark[4] = e;
    if (go == 0) {
        g_MarksFrame = 0;
    }
    for (i = 0; i < g_MarksFrame / 18 && i < 5; i++) {
        p = Judges_DrawMark(ot, p, i, mark[i], x, y + i * 16);
    }
    if (g_MarksFrame > 120) {
        p = Judges_DrawTotal(ot, p, total, x + 16, y + 92);
    }
    if (i != 0 && g_MarksShown != i) {
        Sound_PlayEffect(0x1B, 0x80);
        g_MarksShown = i;
    }
    if (g_MarksFrame == 120) {
        Sound_PlayEffect(0x1B, 0x80);
    }
    p = _panel_page(ot, p, GetTPage(0, 0, 0x140, 0));
    g_MarksFrame++;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_DrawMarks);
#endif

#ifdef NON_MATCHING
/* Sort 5 numbers, biggest first; order: where each one was */
void Judges_Sort(s16 *v, s16 *order) {
    s32 i, k;
    s16 w;

    for (i = 0; i < 5; i++) {
        order[i] = i;
    }
    for (i = 0; i < 5; i++) {
        for (k = i + 1; k < 5; k++) {
            if (v[i] < v[k]) {
                w = v[i], v[i] = v[k], v[k] = w;
                w = order[i], order[i] = order[k], order[k] = w;
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_Sort);
#endif

u32 *Judges_DrawDigit(u32 *ot, u32 *p, s32 digit, s32 x, s32 y, s32 kind);

#ifdef NON_MATCHING
/* The digits of a mark as 12.3 (kind 0 small, 1 big); 10 is the point */
#define HP_NUMBER(p, value, x, y, step, kind)                              \
    if ((value) / 100 != 0) {                                              \
        p = Judges_DrawDigit(ot, p, (value) / 100, x, y, kind);               \
    }                                                                      \
    p = Judges_DrawDigit(ot, p, (value) / 10 % 10, (x) + (step), y, kind);    \
    p = Judges_DrawDigit(ot, p, 10, (x) + (step) * 2, y, kind);               \
    p = Judges_DrawDigit(ot, p, (value) % 10, (x) + (step) * 3, y, kind)

/* One judge: what is judged, the mark, and the sign behind it */
u32 *Judges_DrawMark(u32 *ot, u32 *p, s32 row, s16 mark, s32 x, s32 y) {
    static const struct {
        u8 u, v, w, h;
    } labels[5] = {
        {0x00, 0x00, 0x80, 12}, {0x80, 0x00, 0x40, 12}, {0xC0, 0x00, 0x38, 12}, {0x00, 0x0C, 0x40, 12}, {0x40, 0x0C, 0x68, 12},
    };

    p = _panel_sprite(ot, p, x - 160, y - 120, labels[row].u, labels[row].v, labels[row].w, labels[row].h, 0x300, 0x1D2, 0);
    HP_NUMBER(p, mark, x + 0x88, y, 8, 0);
    return _panel_sprite(ot, p, x + 8, y - 116, 0xB0, 0x28, 24, 8, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_DrawMark);
#endif

#ifdef NON_MATCHING
/* The total */
u32 *Judges_DrawTotal(u32 *ot, u32 *p, s16 total, s32 x, s32 y) {
    p = _panel_sprite(ot, p, x - 160, y - 120, 0xD0, 0x18, 40, 12, 0x300, 0x1D2, 0);
    HP_NUMBER(p, total, x + 0x40, y - 12, 16, 1);
    return _panel_sprite(ot, p, x - 16, y - 124, 0xB0, 0x18, 32, 16, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_DrawTotal);
#endif

#ifdef NON_MATCHING
/* A digit, small (8 x 12) or big (16 x 24) */
u32 *Judges_DrawDigit(u32 *ot, u32 *p, s32 digit, s32 x, s32 y, s32 kind) {
    s32 w = kind == 0 ? 8 : 16;

    return _panel_sprite(ot, p, x - 160, y - 120, (kind == 0 ? 0xA8 : 0) + digit * w, kind == 0 ? 0x0C : 0x18, w,
                         kind == 0 ? 12 : 24, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Judges_DrawDigit);
#endif

#include "ovl/shared/EndMenu_Draw.c"

#include "ovl/shared/EndMenu_DrawItems.c"

#include "ovl/shared/RetiredMenu_Run.c"

#include "ovl/shared/Ranking_Run.c"

#include "ovl/shared/Ranking_Draw.c"

#include "ovl/shared/HalfPipeRecords_DrawTable.c"

#include "ovl/shared/Records_DrawRow.c"

#include "ovl/shared/HalfPipeRecords_DrawTrickName.c"

#include "ovl/shared/HalfPipeRecords_DrawPoints.c"

#include "ovl/shared/Run_EnterRecords__omt.c"

#include "ovl/shared/RunName_Enter.c"

#include "ovl/shared/AfterRun_Menu2.c"

#include "ovl/shared/AfterRun_Draw2.c"

#include "ovl/shared/Records_DrawArrows.c"

#include "ovl/shared/Vector_FromAngles.c"

#include "ovl/shared/Vector_ToAngles.c"

#include "ovl/shared/Replay_Pack.c"

#include "ovl/shared/Pack_Open.c"

#include "ovl/shared/Replay_Unpack.c"

#include "ovl/shared/NearModel_Draw.c"

#include "ovl/shared/NearModel_ClipCode.c"

#include "ovl/shared/NearModel_IsSmall.c"

#include "ovl/shared/NearModel_DrawTF3L.c"

#include "ovl/shared/NearModel_DrawTG3L.c"

#include "ovl/shared/NearModel_DrawNG3.c"

#include "ovl/shared/NearModel_DrawTNG3.c"

#include "ovl/shared/NearModel_DrawTNF3.c"

#include "ovl/shared/NearModel_SetClip.c"

#include "ovl/shared/NearModel_SetNearest.c"

#include "ovl/shared/NearModel_SetFar.c"

#include "ovl/shared/Vector_Length.c"

#include "ovl/shared/Vector_LengthRounded.c"

#include "ovl/shared/Vector_Between.c"

#include "ovl/shared/Line_CrossPlane.c"

#include "ovl/shared/Text_FromNumber.c"

#include "ovl/shared/Text_SetPage.c"

#include "ovl/shared/Text_DrawLetters.c"

#include "ovl/shared/Text_Draw.c"

#include "ovl/shared/Text_DrawInGrid.c"

#include "ovl/shared/Font_ClearAll.c"

#include "ovl/shared/Font_AddTim.c"

#include "ovl/shared/Font_SetColor.c"

#include "ovl/shared/Font_SetColorMode.c"

#include "ovl/shared/World_TurnBackLong.c"

#include "ovl/shared/World_TurnBack.c"

#include "ovl/shared/World_Turn.c"

#include "ovl/shared/World_SetTurn.c"

#include "ovl/shared/RacePads_SetButtons.c"

#include "ovl/shared/Model_SetUpPackets.c"

#include "ovl/shared/Draw_AddSprite.c"

#include "ovl/shared/Draw_AddMode.c"

#include "ovl/shared/Image_LoadSprite.c"

#include "ovl/shared/Parts_Init.c"

#include "ovl/shared/Anim_SetLights.c"

#include "ovl/shared/Anim_PlayFrame.c"

#include "ovl/shared/Anim_DoKey.c"

#include "ovl/shared/Parts_Find.c"

#include "ovl/shared/Parts_FindListed.c"

#include "ovl/shared/Parts_Take.c"

#include "ovl/shared/Parts_Release.c"

#include "ovl/shared/Parts_Swap.c"

#include "ovl/shared/Anim_Relocate.c"

#include "ovl/shared/Anim_PlayFrameBack.c"

#include "ovl/shared/Anim_DoKeyBack.c"
