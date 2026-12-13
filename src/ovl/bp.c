#define OVL_BP
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/bp/nonmatchings/bp"

extern void State_FreeFiles(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_bp_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_bp_entry);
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

#include "ovl/shared/Hud_DrawSigns__bp.c"

#include "ovl/shared/Race_SetPlaces2.c"

#include "ovl/shared/Race_BumpRiders2.c"

#include "ovl/shared/Race_MeasureSpeeds2.c"

#include "ovl/shared/Race_TotalPoints.c"

#include "ovl/shared/Rider_Restart2.c"

#include "ovl/shared/Figure_PlaceAt.c"

#include "ovl/shared/Rider_PassCheckpoint2.c"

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

#include "ovl/shared/Course_Load2__bp.c"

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

INCLUDE_ASM("asm/ovl/bp/nonmatchings/bp", RaceSound_Load);

#include "ovl/shared/RaceSound_LoadFiles.c"

#include "ovl/shared/Figure_Play.c"

void Race_ClearSpare(s32 demo) {
}

#include "ovl/shared/Board_SetSpeeds.c"

#include "ovl/shared/Rider_Move.c"

#include "ovl/shared/Rider_SaveState2.c"

#include "ovl/shared/Rider_LoadState2.c"

#include "ovl/shared/Rider_SetMatrices2.c"

#include "ovl/shared/Rider_PutOnGround.c"

#include "ovl/shared/Voices_AreSilent.c"

INCLUDE_ASM("asm/ovl/bp/nonmatchings/bp", Speaker_Say);

#include "ovl/shared/Rider_Cry.c"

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

#include "ovl/shared/Hud_DrawTrickName.c"

#include "ovl/shared/Trick_GetName.c"

#include "ovl/shared/Hud_DrawStartSign.c"

#include "ovl/shared/Hud_DrawBigWords.c"

#include "ovl/shared/Hud_DrawCourseSign.c"

#include "ovl/shared/Hud_DrawPlace.c"

#include "ovl/shared/Rider_IsOnScreen2.c"

#include "ovl/shared/Hud_BlinkRiderMark.c"

#include "ovl/shared/Hud_DrawScore2.c"

#include "ovl/shared/Hud_DrawFalls.c"

#include "ovl/shared/Hud_DrawTurns.c"

extern RECT g_TrickPanelPaletteArea;
extern s32 g_ComboSpeedNeeded;  /* speed needed for the next bonus */
extern s32 g_TrickPanelBlankPalette[32];
extern u_long g_TrickPanelPalette[];
extern s32 g_InComboZone;
extern u32 *TrickPanel_Draw(u32 *ot, u32 *p, s16 x, s16 y, s16 bx, s16 by, s16 frame, s16 power);
extern u32 *Combo_Draw(u32 *ot, u32 *p, s16 hold, s16 points, s16 fast, s16 fall, s16 x, s16 y);

#ifdef NON_MATCHING
/* The trick panel: picture frame of the practice rider and the power bar,
   which shows how hard the rider flips and spins. Without the panel only the
   palette is put back. */
void TrickPanel_Update(ShWidget *w, s16 frame, s32 flip, s32 spin, s32 on) {
    RECT rect = g_TrickPanelPaletteArea;
    s32 power;

    if (on != 0) {
        power = (flip < 0 ? -flip : flip) + (spin < 0 ? -spin : spin);
        if (power >= 0x100) {
            power = 0xFF;
        }
        g_NextPrim = TrickPanel_Draw((u32 *)(w->unk4 + 0xC), g_NextPrim, 8, 16, 8, 112, frame, power * 100 / 255);
        LoadImage(&rect, g_TrickPanelPalette);
    } else {
        LoadImage(&rect, (u_long *)g_TrickPanelBlankPalette);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_Update);
#endif

#ifdef NON_MATCHING
/* The points of the combo: new points of the rider (at 0x860, taken once) and
   500 for a landing at high speed; stopped by a fall */
void Combo_Update(ShWidget *w, u8 *r, s16 hold) {
    s32 points, fast, fall;

    if (*(s32 *)(r + 0xD0) == 0) {
        g_ComboSpeedNeeded = 0;
    }
    points = *(s32 *)(r + RIDER_JUMP + TRICK_TOTAL);
    if (g_InComboZone == -1 && *(s16 *)(r + RIDER_LAST_AIR) == 0 && *(s16 *)(r + 0xEE) != 0 &&
        *(s32 *)(r + 0x148) == -1 && *(s32 *)(r + RIDER_SPEED) >= g_ComboSpeedNeeded) {
        points += 500;
        g_ComboSpeedNeeded = 0xE610;
    }
    *(s32 *)(r + RIDER_JUMP + TRICK_TOTAL) = 0;
    fast = *(s32 *)(r + RIDER_SPEED) > 0xE610 && *(s16 *)(r + RIDER_RAIL) == 3 ? -1 : 0;
    fall = *(s32 *)(r + RIDER_LAST_FALL) == 0 && *(s32 *)(r + RIDER_FALL) != 0 ? -1 : 0;
    g_NextPrim = Combo_Draw((u32 *)(w->unk4 + 0xC), g_NextPrim, hold, (s16)points, fast, fall, 250, 200);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Combo_Update);
#endif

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

#include "ovl/shared/Rider_HitWalls2__bp.c"

#include "ovl/shared/Rider_CrossLines2.c"

#include "ovl/shared/Rider_HitPost2.c"

#include "ovl/shared/Walls_ClearSeenPosts.c"

#include "ovl/shared/Line_CrossLine.c"

#include "ovl/shared/Lines_Cross.c"

#include "ovl/shared/Lines_Cross16.c"

#include "ovl/shared/Rider_Bounce__bp.c"

#include "ovl/shared/Rider_SlideAlong__bp.c"

#include "ovl/shared/Race_ShowStart.c"

#include "ovl/shared/Rider_SetPose2.c"

INCLUDE_ASM("asm/ovl/bp/nonmatchings/bp", s_comb_80073AFC);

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

#include "ovl/shared/Hud_DrawScoreLabels2.c"

#include "ovl/shared/Hud_DrawBestLabels2.c"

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

#include "ovl/shared/Hud_DrawBest2.c"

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

#include "ovl/shared/TrackCamera_Start.c"

#include "ovl/shared/TrackCamera_Move2.c"

/* ---- the trick panel: which buttons to press, the name of the trick, the
   power bar, and the points of the combo. Every function that draws takes the
   ordering table entry and the next free packet and returns the packet after
   its own. ---- */
typedef struct {
    s16 from, to; /* frames of the demonstration */
    s16 trick;
} BpStep;
typedef struct {
    BpStep e[10];
} BpSteps;
typedef struct {
    char line[2][16];
} BpName;
typedef struct {
    BpName e[10];
} BpNames;
typedef struct {
    s16 u, v;   /* place in the texture */
    s16 cx, cy; /* palette */
    s16 a, b;   /* place on the panel, or the size */
} BpIcon;

extern BpSteps g_PanelSteps;
extern BpNames g_PanelTrickNames;
extern s16 g_PanelButtons[10][3]; /* the (up to 3) buttons of each trick, -1 = none */
extern s32 g_ComboPulse;        /* counts for the pulse of the points */
extern s16 g_PanelBlink;        /* counts for the blinking buttons, 0 to 9 */
extern s16 g_PanelLastFrame;        /* frame of the demonstration shown last */
extern s16 g_PanelFullFrames;        /* frames with full power */
extern s32 g_ComboPoints;        /* points of the combo */
extern s32 g_ComboFrame;        /* frames, for the size of the sign */
extern s32 g_ComboColour;        /* its colour */
extern s32 g_ComboTricks;        /* tricks of the combo after the first */
extern s32 g_ComboSoundWait;        /* frames to the next sound */
extern void Sound_PlayEffect();
extern int strlen();

#ifdef NON_MATCHING
/* Start the combo from nothing */
void Combo_Clear(void) {
    g_ComboPoints = 0;
    g_ComboFrame = 0;
    g_ComboColour = 0;
    g_ComboTricks = 0;
    g_ComboSoundWait = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Combo_Clear);
#endif

#ifdef NON_MATCHING
u32 *TrickPanel_DrawPower(u32 *ot, u32 *p, s32 x, s32 y, s16 power);
u32 *TrickPanel_DrawFrame();
u32 *TrickPanel_DrawPad();
u32 *TrickPanel_LightButton(u32 *ot, u32 *p, s32 x, s32 y, s16 button);
u32 *TrickPanel_DrawName(u32 *ot, u32 *p, s16 x, s16 y, s16 trick);
u32 *TrickPanel_DrawButtons(u32 *ot, u32 *p, s16 x, s16 y, s16 trick);
u32 *TrickPanel_DrawText(u32 *ot, u32 *p, u8 *text, s16 x, s16 y);

#include "ovl/shared/panel_sprite.h"

/* The whole panel at (x, y), the bar at (bx, by), for a frame of the
   demonstration */
u32 *TrickPanel_Draw(u32 *ot, u32 *p, s16 x, s16 y, s16 bx, s16 by, s16 frame, s16 power) {
    BpSteps t = g_PanelSteps;
    s32 i, n;

    for (i = 0; i < 10; i++) {
        if (frame == t.e[i].from && g_PanelLastFrame == frame - 1) {
            Sound_PlayEffect(0x14, 0x7F);
            break;
        }
    }
    for (i = 0; i < 10; i++) {
        if (frame >= t.e[i].from && frame <= t.e[i].to) {
            p = TrickPanel_DrawName(ot, p, x, y, t.e[i].trick);
            p = _panel_page(ot, p, GetTPage(0, 0, 0x140, 0x100));
            break;
        }
    }
    p = TrickPanel_DrawPower(ot, p, bx, by, power);
    for (i = 0; i < 10; i++) {
        if (frame >= t.e[i].from && frame <= t.e[i].to) {
            p = TrickPanel_DrawButtons(ot, p, (s16)(x + 4), (s16)(y + 0x4E), t.e[i].trick);
        }
    }
    p = TrickPanel_DrawFrame(ot, p, x, y);
    for (i = 0; i < 10; i++) {
        if (frame >= t.e[i].from && frame <= t.e[i].to) {
            for (n = 0; n < 3; n++) {
                if ((i >= 2 && i <= 6) || i == 9 || g_PanelBlink < 5) { /* held, or blinking */
                    p = TrickPanel_LightButton(ot, p, x, y, g_PanelButtons[i][n]);
                }
            }
        }
    }
    p = _panel_page(ot, p, GetTPage(0, 0, 0x140, 0));
    p = TrickPanel_DrawPad(ot, p, x, y);
    p = _panel_page(ot, p, GetTPage(1, 0, 0x140, 0));
    if (++g_PanelBlink >= 10) {
        g_PanelBlink = 0;
    }
    g_PanelLastFrame = frame;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_Draw);
#endif

#ifdef NON_MATCHING
/* Count the combo (if the game is not held) and draw its sign around (x, y).
   points: of the trick just landed, 300 or more count. They run out by 5 a
   frame, except while `fast`, and `fall` ends the combo. */
u32 *Combo_Draw(u32 *ot, u32 *p, s16 hold, s16 points, s16 fast, s16 fall, s16 x, s16 y) {
    POLY_GT4 *g = (POLY_GT4 *)p;
    s32 size, colour, a, b, w, h;

    if (hold == 0) {
        if (points >= 300) {
            if (g_ComboPoints != 0) {
                if (++g_ComboTricks >= 15) {
                    g_ComboTricks = 14;
                }
                g_ComboPoints += points - 300 + (g_ComboTricks * 10 + 10) * 5;
            } else {
                g_ComboTricks = 0;
                g_ComboPoints = points - 300;
            }
        }
        if (fast != 0) {
            g_ComboPoints += 5;
        }
        if (fall != 0) {
            g_ComboTricks = 0;
            g_ComboPoints = 0;
        }
        if (g_ComboPoints != 0) {
            g_ComboPoints -= 5;
            if (g_ComboPoints < 0) {
                g_ComboPoints = 0;
            }
            if (++g_ComboFrame == 100) {
                g_ComboFrame = 0;
                g_ComboColour++;
            }
            if (g_ComboSoundWait >= 6) {
                Sound_PlayEffect(0x13, 0x7F);
                g_ComboSoundWait = 0;
            }
            g_ComboSoundWait++;
        }
    }
    g_ComboPulse = (g_ComboPulse + 1) % 768;
    a = g_ComboPulse % 32 - 16;
    b = g_ComboPulse % 24 - 12;
    size = g_ComboFrame * 3 + 80;
    w = size * 64 / 250 * ((a < 0 ? -a : a) + 48) / 48;
    h = size * 24 / 250 * ((b < 0 ? -b : b) + 48) / 48;

    setPolyGT4(g);
    g->tpage = GetTPage(0, 0, 0x140, 0x90);
    g->clut = 0x753A;
    g->u0 = 0x80, g->v0 = 0x90;
    g->u1 = 0xBF, g->v1 = 0x90;
    g->u2 = 0x80, g->v2 = 0xA7;
    g->u3 = 0xBF, g->v3 = 0xA7;
    colour = g_ComboColour % 6 + 1;
    g->r0 = g->g0 = g->b0 = 0xC0;
    g->r1 = g->g1 = g->b1 = 0xC0;
    g->r2 = g->r3 = colour & 1 ? 0xC0 : 0;
    g->g2 = g->g3 = colour & 2 ? 0xC0 : 0;
    g->b2 = g->b3 = colour & 4 ? 0xC0 : 0;
    g->x0 = g->x2 = x - (w / 2 + 160);
    g->x1 = g->x3 = x - (w / 2 + 160) + w;
    g->y0 = g->y1 = y - (h / 2 + 120);
    g->y2 = g->y3 = y - (h / 2 + 120) + h;
    addPrim(ot, g);
    return (u32 *)(g + 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Combo_Draw);
#endif

#ifdef NON_MATCHING
/* The power bar, 0 to 100; blinking when full */
u32 *TrickPanel_DrawPower(u32 *ot, u32 *p, s32 x, s32 y, s16 power) {
    POLY_G4 *g;
    s32 c;

    p = _panel_sprite(ot, p, x - 160, y - 24, 0x80, 0x80, 128, 16, 0x390, 0x1D4, 0);
    if (power != 0) {
        if (power == 100) {
            g_PanelFullFrames++;
        } else {
            g_PanelFullFrames = 0;
        }
        g = (POLY_G4 *)p;
        setPolyG4(g);
        if (g_PanelFullFrames != 0) {
            c = g_PanelFullFrames & 1 ? 0x80 : 0xC0;
            g->r0 = g->g0 = g->r1 = g->g1 = c;
            g->r2 = g->g2 = g->r3 = g->g3 = c;
            g->b0 = g->b1 = g->b2 = g->b3 = 0xC0;
        } else {
            g->r0 = g->g0 = g->r2 = g->g2 = 0;
            g->r1 = g->g1 = g->r3 = g->g3 = power * 128 / 100;
            g->b0 = g->b1 = g->b2 = g->b3 = 0x80;
        }
        g->x0 = g->x2 = x - 138;
        g->x1 = g->x3 = x - 138 + power;
        g->y0 = g->y1 = y - 19;
        g->y2 = g->y3 = y - 11;
        addPrim(ot, g);
        p = (u32 *)(g + 1);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_DrawPower);
#endif

#ifdef NON_MATCHING
/* The lower part of the panel */
u32 *TrickPanel_DrawFrame(u32 *ot, u32 *p, s32 x, s32 y) {
    return _panel_sprite(ot, p, x - 160, y - 58, 0, 0x80, 128, 32, 0x320, 0x1D4, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_DrawFrame);
#endif

#ifdef NON_MATCHING
/* The picture of the pad */
u32 *TrickPanel_DrawPad(u32 *ot, u32 *p, s32 x, s32 y) {
    return _panel_sprite(ot, p, x - 160, y - 120, 0, 0, 128, 96, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_DrawPad);
#endif

#ifdef NON_MATCHING
/* Light up a button of the pad (-1 or 10 = none) */
u32 *TrickPanel_LightButton(u32 *ot, u32 *p, s32 x, s32 y, s16 button) {
    static const BpIcon icons[10] = {
        {0x00, 0x60, 0x300, 0x1D3, 24, 29}, {0x10, 0x60, 0x310, 0x1D3, 24, 39},
        {0x20, 0x60, 0x320, 0x1D3, 19, 34}, {0x30, 0x60, 0x330, 0x1D3, 30, 34},
        {0x00, 0x70, 0x380, 0x1D3, 25, 6},  {0x10, 0x70, 0x390, 0x1D3, 86, 6},
        {0xA0, 0x60, 0x330, 0x1D4, 25, 0},  {0xB0, 0x60, 0x340, 0x1D4, 86, 0},
        {0x40, 0x60, 0x340, 0x1D3, 88, 45}, {0x50, 0x60, 0x350, 0x1D3, 78, 35},
    };
    const BpIcon *c = &icons[button];

    if (button >= 0 && button != 10) {
        p = _panel_sprite(ot, p, x - 160 + c->a, y - 120 + c->b, c->u, c->v, 16, 16, c->cx, c->cy, 1);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_LightButton);
#endif

#ifdef NON_MATCHING
/* The name of a trick, one line or two */
u32 *TrickPanel_DrawName(u32 *ot, u32 *p, s16 x, s16 y, s16 trick) {
    BpNames names = g_PanelTrickNames;
    BpName *n = &names.e[trick];

    p = TrickPanel_DrawText(ot, p, (u8 *)n->line[0], (s16)(x + 4), (s16)(y + 64));
    if (n->line[1][0] != 0) {
        p = TrickPanel_DrawText(ot, p, (u8 *)n->line[1], (s16)(x + 4), (s16)(y + 76));
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_DrawName);
#endif

#ifdef NON_MATCHING
/* The signs of a trick's buttons in a row, in the middle of the panel */
u32 *TrickPanel_DrawButtons(u32 *ot, u32 *p, s16 x, s16 y, s16 trick) {
    static const BpIcon icons[11] = {
        {0x40, 0x70, 0x3C0, 0x1D3, 16, 16}, {0x50, 0x70, 0x3D0, 0x1D3, 16, 16},
        {0x60, 0x70, 0x3E0, 0x1D3, 16, 16}, {0x70, 0x70, 0x3F0, 0x1D3, 16, 16},
        {0xC0, 0x60, 0x350, 0x1D4, 32, 16}, {0x80, 0x70, 0x370, 0x1D4, 32, 16},
        {0xE0, 0x60, 0x360, 0x1D4, 32, 16}, {0xA0, 0x70, 0x380, 0x1D4, 32, 16},
        {0x30, 0x70, 0x3B0, 0x1D3, 16, 16}, {0x20, 0x70, 0x3A0, 0x1D3, 16, 16},
        {0x80, 0x60, 0x300, 0x1D4, 16, 16},
    };
    const BpIcon *c;
    s32 width = 0;
    s32 left = 0;
    s32 i;

    if (trick == 9) { /* the last one: only the second sign, at the left */
        c = &icons[1];
        return _panel_sprite(ot, p, x - 144, y - 120, c->u, c->v, c->a, c->b, c->cx, c->cy, 0);
    }
    for (i = 0; i < 3; i++) {
        if (g_PanelButtons[trick][i] != -1) {
            width += icons[g_PanelButtons[trick][i]].a + (i != 2 ? 4 : 0);
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_PanelButtons[trick][i] != -1) {
            c = &icons[g_PanelButtons[trick][i]];
            p = _panel_sprite(ot, p, left + (128 - width) / 2 + x - 160, y - 120, c->u, c->v, c->a, c->b, c->cx, c->cy, 0);
            left += c->a + 4;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_DrawButtons);
#endif

#ifdef NON_MATCHING
/* Text in the small font, 8 x 12 a letter. A space leaves its packet unused. */
u32 *TrickPanel_DrawText(u32 *ot, u32 *p, u8 *text, s16 x, s16 y) {
    s32 len = (s16)strlen(text);
    s32 i, c;

    for (i = 0; i < len; i++, p += sizeof(SPRT) / 4) {
        c = text[i] - ' ';
        if (c != 0) {
            _panel_sprite(ot, p, x - 160 + i * 8, y - 120, c % 16 * 8, c / 16 * 12, 8, 12, 0x3E0, 0x1CC, 0);
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, TrickPanel_DrawText);
#endif

#include "ovl/shared/CourseRecords_Run.c"

#include "ovl/shared/CourseRecords_Draw.c"

#include "ovl/shared/CourseRecords_DrawTables.c"

#include "ovl/shared/CourseRecords_DrawTimes.c"

#include "ovl/shared/CourseRecords_DrawTricks.c"

#include "ovl/shared/CourseRecords_DrawTotals.c"

#include "ovl/shared/Records_DrawRow.c"

#include "ovl/shared/Records_DrawTime.c"

#include "ovl/shared/Records_DrawText.c"

#include "ovl/shared/Records_DrawPoints.c"

#include "ovl/shared/Records_DrawArrows.c"

#include "ovl/shared/Run_EnterRecords.c"

#include "ovl/shared/Bits_Count.c"

#include "ovl/shared/RunName_Enter.c"

#include "ovl/shared/AfterRun_Menu.c"

#include "ovl/shared/AfterRun_Draw.c"

#include "ovl/shared/MatchPanel_SlideIn.c"

#include "ovl/shared/MatchPanel_Menu.c"

#include "ovl/shared/MatchPanel_Draw.c"

#include "ovl/shared/MatchPanel_DrawNumber.c"

#include "ovl/shared/EndMenu_Draw.c"

#include "ovl/shared/EndMenu_DrawItems.c"

#include "ovl/shared/RetiredMenu_Run.c"

#include "ovl/shared/BoardPanel_Run.c"

#include "ovl/shared/BoardPanel_Draw.c"

#include "ovl/shared/BoardPanel_DrawTitle.c"

#include "ovl/shared/BoardPanel_DrawName.c"

#include "ovl/shared/BoardPanel_DrawLabels.c"

#include "ovl/shared/BoardPanel_DrawBar.c"

#include "ovl/shared/BoardPanel_DrawBoard.c"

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
