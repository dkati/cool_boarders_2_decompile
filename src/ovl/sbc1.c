#define OVL_SBC1
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/sbc1/nonmatchings/sbc1"

extern void State_FreeFiles(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_sbc1_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_sbc1_entry);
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

#include "ovl/shared/Hud_DrawSigns__omt.c"

#include "ovl/shared/Race_SetPlaces2.c"

#include "ovl/shared/Race_BumpRiders2.c"

#include "ovl/shared/Race_MeasureSpeeds2.c"

#include "ovl/shared/Race_TotalPoints.c"

#include "ovl/shared/Rider_Restart2.c"

#include "ovl/shared/Figure_PlaceAt.c"

#include "ovl/shared/Rider_PassCheckpoint2.c"

extern ShContest *g_Contest; /* the contest */
extern s32 g_ContestOrder[8]; /* riders in order of placing */
extern s32 g_ContestPlaces[];  /* the place of each rider */
extern s32 Contest_MakeJump();
extern void Contest_Rank();

#ifdef NON_MATCHING
/* Let computer rider i of the contest jump: his score and trick name of this run */
static void _contest_jump(s32 i) {
    ShContest *t = g_Contest;
    char *name[2];

    name[0] = (char *)&t->e[i].s[t->run].line1;
    name[1] = (char *)&t->e[i].s[t->run].line2;
    t->e[i].score[t->run] = Contest_MakeJump(t->e[i].score[0], i, name, g_Riders[0] + 0x888);
}

/* The computer riders' jumps in the contest. when == -1, before the player's
   run: in the first round of all everybody jumps, later only those placed
   before the player. Else, after his run: those who did not jump yet. */
void Contest_LetOthersJump(s32 when) {
    ShContest *t = g_Contest;
    s32 who = g_Race->rider;
    s32 run = t->run;
    s32 i, before;

    if (when == -1) {
        if (t->round == 0 && run == 0) {
            for (i = 0; i < 8; i++) {
                if (i != who) {
                    _contest_jump(i);
                }
            }
            Contest_Rank(1, g_ContestOrder, t);
        } else {
            Contest_Rank(t->round > 0 && run == 0 ? 3 : 1, g_ContestOrder, t);
            before = g_ContestPlaces[who];
            for (i = 0; i < before; i++) {
                _contest_jump(g_ContestOrder[i]);
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (t->e[i].score[run] < 0) {
                _contest_jump(i);
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_LetOthersJump);
#endif

#include "ovl/shared/Run_Finished__sbc1.c"

#include "ovl/shared/Contest_Clear.c"

#include "ovl/shared/RaceSound_Pause.c"

#include "ovl/shared/RaceSound_ResumeMusic.c"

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

#include "ovl/shared/Course_Load2__sbc1.c"

#include "ovl/shared/Course_AllocParts.c"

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

void Race_ClearSpare(s32 demo) {
}

#include "ovl/shared/Board_SetSpeeds.c"

#include "ovl/shared/Rider_Move.c"

#include "ovl/shared/Rider_SaveState2.c"

#include "ovl/shared/Rider_LoadState2.c"

#include "ovl/shared/Rider_SetMatricesTilted.c"

#include "ovl/shared/Rider_PutOnGround.c"

#include "ovl/shared/Voices_AreSilent.c"

#include "ovl/shared/Speaker_Say.c"

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", Rider_Cry2);

extern s16 g_ContestPoints[2][3][8]; /* points by difficulty, course and rider */
extern s16 g_ContestPointsAsRider0[2][3][8]; /* the same when the player is rider 0 */
extern s16 g_ContestPointsChange[2][3][8]; /* more or less points by g_SetupPlace */
extern s16 g_ContestLandChance[2][8];    /* chance in % to land the jump */
extern char g_SpaceText2[];       /* " " */
extern char g_MissText[];       /* "<Miss>" */
extern s16 g_ContestFell[];        /* 0: the rider fell in the first run */
extern s32 g_HardMode2;      /* difficulty */
extern s32 g_GrabPoints2[];    /* points of each grab */
extern u16 g_SpeedPoints2[];
extern u16 g_LandingPoints2[];
extern s16 g_GrabPairs2[];
extern s32 g_SetupStage, g_SetupPlace;
extern s32 Trick_GetName(u8 *t, char *s, s32 part);
extern void Trick_LosePoints();
extern s32 Trick_AddUp();
extern char *strcat();
extern char *strcpy();
extern int rand();

#ifdef NON_MATCHING
/* The trick that grab g counts as: some have two ids */
static s32 _contest_grab(u8 *cmd, s32 g) {
    s32 id = *(s16 *)(cmd + g * 0x48 + 6);
    s32 i;

    for (i = 0; i < 5; i++) {
        if (id == g_GrabPairs2[i * 2] || id == g_GrabPairs2[i * 2 + 1]) {
            return g_GrabPairs2[i * 2];
        }
    }
    return id;
}

/* Make up the jump of computer rider i: choose points near those he should
   get here, build a trick from them (v is laid out like the player's jump, see
   Trick_CountPoints2), write its name and return its points. first: the score of
   his first run, or below 0. Nobody gets the same sum as another rider. */
s32 Contest_MakeJump(s32 first, u32 i, char **name, u8 *cmd) {
    s32 store[0x34 / 4];
    u8 *v = (u8 *)store;
    s32 second = first >= 0;
    s32 course = g_Race->course - 10;
    s32 hard = g_HardMode2;
    s32 want, left, n, k, points, most1, most2, g, g2, id, sum;

    for (k = 0; k < 0x34 / 4; k++) {
        store[k] = 0;
    }
    *(s16 *)(v + TRICK_GRAB1) = -1;
    *(s16 *)(v + TRICK_GRAB2) = -1;
    *(s16 *)(v + TRICK_MADE) = -1;
    if (!second) {
        g_ContestFell[i] = -1;
    }
    want = (g_Race->rider != 0 ? g_ContestPoints : g_ContestPointsAsRider0)[hard][course][i];
    if (hard != 0) {
        want -= course == 2 ? 150 : 200;
    }
    if (g_SetupStage >= 2) {
        want += g_ContestPointsChange[hard][course][g_SetupPlace];
    }
    v[TRICK_FAKIE] = want < 701 ? rand() % 2 * 40 : 40;
    v[TRICK_HOLD] = (rand() % 3 + 3) * 10;
    k = rand() % 8;
    v[TRICK_LANDING] = g_LandingPoints2[k];
    if (k != 0 && (want >= 701 || (u32)(want - 501) < 50 || rand() % 2 != 0)) {
        v[TRICK_BACKSIDE] = 30;
    }
    left = want - (v[TRICK_FAKIE] + v[TRICK_HOLD] - (v[TRICK_LANDING] + v[TRICK_BACKSIDE]));

    /* the more points, the better the two grabs */
    n = (left - 1) / 100 - 1;
    if (n < 0) {
        n = 0;
    }
    switch (i) {
    case 0:
    case 7:
        n = n >= 5 ? 4 : n;
        break;
    case 3:
    case 6:
        n = n >= 4 ? 3 : n;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        n = n >= 3 ? 2 : n;
        break;
    }
    most1 = n == 1 || n == 3 ? 6 : 12;
    most2 = n == 3 || n == 4 ? 12 : n == 1 || n == 2 ? 6 : -1; /* -1: one grab */
    g = rand() % (most1 + 1);
    *(s16 *)(v + TRICK_GRAB1) = g;
    if (most2 >= 0) {
        id = _contest_grab(cmd, g);
        do {
            do {
                g2 = rand() % (most2 + 1);
            } while (g2 == 0 || g2 == 6);
        } while (_contest_grab(cmd, g2) == id);
        *(s16 *)(v + TRICK_GRAB2) = g2;
    }
    for (k = 0; k < 2; k++) {
        g = *(s16 *)(v + TRICK_GRAB1 + k * 2);
        n = g >= 0 ? g_GrabPoints2[g] : 0;
        v[TRICK_GRABS + k] = k != 0 ? n + n / 2 : n;
    }
    n = v[TRICK_GRABS] + v[TRICK_GRABS + 1];
    if (left < n) {
        left = n;
    }
    v[TRICK_SPEED] = g_SpeedPoints2[rand() % 4 + 12];
    left -= n + v[TRICK_SPEED];
    *(s16 *)(v + TRICK_LENGTH) = rand() % 30 + 20;

    /* half turns for the rest */
    n = (left - 20) / 50 - 1;
    if (n <= 0) {
        n = 0;
        v[TRICK_LANDING] = 0;
        v[TRICK_BACKSIDE] = 0;
    }
    *(s16 *)(v + TRICK_SPIN) = n * 50;
    *(s16 *)(v + TRICK_HALF_TURNS) = n;

    /* he may fall, but not twice */
    k = second ? g_ContestFell[i] : -1;
    if (rand() % 100 < g_ContestLandChance[hard][i] || k == 0) {
        n = Trick_GetName(v, name[0], 0);
        n += Trick_GetName(v, name[1], 1);
        if (n + 2 < 0x23) { /* fits on one line */
            if (name[0][0] != 0) {
                strcat(name[0], g_SpaceText2);
            }
            if (name[1][0] != 0) {
                strcat(name[0], name[1]);
                name[1][0] = 0;
            }
        }
        g_ContestFell[i] = -1;
    } else {
        Trick_LosePoints(v);
        strcpy(name[0], g_MissText);
        name[1][0] = 0;
        g_ContestFell[i] = 0;
    }
    points = Trick_AddUp(v);
again:
    for (k = 0; k < 8; k++) {
        if (k != i) {
            sum = 0;
            for (n = 0; n < 2; n++) {
                sum += g_Contest->e[k].score[n] < 0 ? 0 : g_Contest->e[k].score[n];
            }
            if (points + (first < 0 ? 0 : first) == sum) {
                points++;
                goto again;
            }
        }
    }
    return points;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_MakeJump);
#endif

#include "ovl/shared/Trick_CountPoints2.c"

#include "ovl/shared/Trick_LosePoints.c"

#include "ovl/shared/Trick_AddUp.c"

#include "ovl/shared/Trick_ReadButtons2.c"

#include "ovl/shared/Rider_WindSpins.c"

#include "ovl/shared/Rider_WindSpin.c"

#include "ovl/shared/Camera_ClearSlopes.c"

#include "ovl/shared/Shadow_Init.c"

#include "ovl/shared/Rider_DrawSpeed.c"

#include "ovl/shared/Hud_DrawTimeLeft.c"

#include "ovl/shared/Hud_DrawReplaySign.c"

#include "ovl/shared/Hud_DrawFakieSign.c"

#include "ovl/shared/Shadow_Draw.c"

#include "ovl/shared/Rider_DrawArrow2.c"

#include "ovl/shared/Hud_DrawJumpPoints.c"

#include "ovl/shared/Hud_DrawTrickDebug.c"

#include "ovl/shared/Hud_DrawTrickName.c"

#include "ovl/shared/Trick_GetName.c"

#include "ovl/shared/Hud_DrawStartSign.c"

#include "ovl/shared/Hud_DrawBigWords.c"

#include "ovl/shared/Hud_DrawCourseSign.c"

#include "ovl/shared/Hud_DrawPlace.c"

#include "ovl/shared/Rider_IsOnScreen2.c"

#include "ovl/shared/Hud_BlinkRiderMark.c"

#include "ovl/shared/Hud_DrawScore.c"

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

#include "ovl/shared/Rider_HitWalls2__omt.c"

#include "ovl/shared/Rider_CrossLines2.c"

#include "ovl/shared/Rider_HitPost2.c"

#include "ovl/shared/Walls_ClearSeenPosts.c"

#include "ovl/shared/Line_CrossLine.c"

#include "ovl/shared/Lines_Cross.c"

#include "ovl/shared/Lines_Cross16.c"

#include "ovl/shared/Rider_Bounce__omt.c"

#include "ovl/shared/Rider_SlideAlong__omt.c"

#include "ovl/shared/Race_ShowStart.c"

#include "ovl/shared/Rider_SetPose2.c"

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_80073AFC);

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

#include "ovl/shared/Rider_OffCourse2.c"

#include "ovl/shared/Rider_PutBack2.c"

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

#include "ovl/shared/Hud_DrawScoreLabels.c"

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

void Race_ClearEvent(s32 demo) {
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

#include "ovl/shared/SixScores_Draw.c"

#include "ovl/shared/SixScores_DrawColumns.c"

#include "ovl/shared/SixScores_DrawScore.c"

#include "ovl/shared/SixScores_DrawTotal.c"

#include "ovl/shared/Contest_Rank.c"

#include "ovl/shared/Contest_SpaceBar.c"

#include "ovl/shared/Contest_ShowResults.c"

#include "ovl/shared/Contest_DrawResults.c"

#include "ovl/shared/Contest_DrawRow.c"

#include "ovl/shared/Contest_DrawTime.c"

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

#include "ovl/shared/s_comb_80095520.c"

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
