#define OVL_BP
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/bp/nonmatchings/bp"

extern void s_comb_8005AEA4(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_bp_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_bp_entry);
#endif

#include "ovl/shared/s_comb_8005AEA4.c"

#include "ovl/shared/Race_SetUp.c"

#include "ovl/shared/Race_Alloc.c"

#include "ovl/shared/Race_Free2.c"

#include "ovl/shared/Race_StartFrame.c"

#include "ovl/shared/s_comb_8005B968.c"

#include "ovl/shared/RaceClock_Start.c"

#include "ovl/shared/RaceClock_Step.c"

#include "ovl/shared/s_comb_8005BA08.c"

#include "ovl/shared/s_comb_8005BA28.c"

#include "ovl/shared/s_comb_8005BB00.c"

#include "ovl/shared/s_comb_8005BBD8.c"

#include "ovl/shared/Race_Loop.c"

#include "ovl/shared/Race_DrawFrame.c"

#include "ovl/shared/Rider_DrawView.c"

#include "ovl/shared/s_comb_8005DE24.c"

#include "ovl/shared/s_comb_8005DEE4.c"

#include "ovl/shared/s_comb_8005DF88.c"

#include "ovl/shared/s_comb_8005E0D8.c"

#include "ovl/shared/Rider_Draw2.c"

#include "ovl/shared/s_comb_8005E9E0.c"

#include "ovl/shared/s_comb_8005EB18.c"

#include "ovl/shared/s_comb_8005EC58.c"

#include "ovl/shared/Rider_RefreshParts2.c"

#include "ovl/shared/Rider_UpdateBoardSound2.c"

#include "ovl/shared/s_omt_8005E874.c"

#include "ovl/shared/s_comb_8005F23C__bp.c"

#include "ovl/shared/Race_SetPlaces2.c"

#include "ovl/shared/Race_BumpRiders2.c"

#include "ovl/shared/Race_MeasureSpeeds2.c"

#include "ovl/shared/s_comb_8005FC1C.c"

#include "ovl/shared/Rider_Restart2.c"

#include "ovl/shared/Figure_PlaceAt.c"

#include "ovl/shared/Rider_PassCheckpoint2.c"

#include "ovl/shared/s_sbc1_8005FBB0__bp.c"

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

#include "ovl/shared/s_bp_8006268C__bp.c"

#include "ovl/shared/s_comb_80063D2C.c"

#include "ovl/shared/s_bp_80062D38.c"

#include "ovl/shared/Race_ClearFlags.c"

#include "ovl/shared/s_comb_80063E24.c"

#include "ovl/shared/s_comb_8006406C.c"

#include "ovl/shared/Camera_Init.c"

#include "ovl/shared/s_bp_80063080.c"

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

void s_comb_80065BA0(s32 demo) {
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

#include "ovl/shared/s_bp_80068BA0.c"

#include "ovl/shared/s_comb_8006A1A0.c"

#include "ovl/shared/s_comb_8006A230.c"

#include "ovl/shared/s_bp_80069028.c"

#include "ovl/shared/Rider_WindSpins.c"

#include "ovl/shared/Rider_WindSpin.c"

#include "ovl/shared/Camera_ClearSlopes.c"

#include "ovl/shared/Shadow_Init.c"

#include "ovl/shared/Rider_DrawSpeed.c"

#include "ovl/shared/s_comb_8006AB40.c"

#include "ovl/shared/s_comb_8006AB94.c"

#include "ovl/shared/s_comb_8006AC14.c"

#include "ovl/shared/Shadow_Draw.c"

#include "ovl/shared/Rider_DrawArrow2.c"

#include "ovl/shared/s_comb_8006B528.c"

#include "ovl/shared/s_comb_8006B920.c"

#include "ovl/shared/s_comb_8006BB20.c"

#include "ovl/shared/s_comb_8006BB5C.c"

#include "ovl/shared/s_comb_8006BC98.c"

#include "ovl/shared/s_comb_8006BCD4.c"

#include "ovl/shared/Rider_IsOnScreen2.c"

#include "ovl/shared/s_comb_8006BE3C.c"

#include "ovl/shared/s_bp_8006A95C.c"

#include "ovl/shared/s_comb_8006C2C8.c"

#include "ovl/shared/s_comb_8006C358.c"

extern RECT D_800962C4;
extern s32 D_80097D80;  /* speed needed for the next bonus */
extern s32 D_8009FCD8[32];
extern u_long D_8009FD18[];
extern s32 D_8009FE70;
extern u32 *func_8008510C(u32 *ot, u32 *p, s16 x, s16 y, s16 bx, s16 by, s16 frame, s16 power);
extern u32 *func_80085824(u32 *ot, u32 *p, s16 hold, s16 points, s16 fast, s16 fall, s16 x, s16 y);

#ifdef NON_MATCHING
/* The trick panel: picture frame of the practice rider and the power bar,
   which shows how hard the rider flips and spins. Without the panel only the
   palette is put back. */
void func_8006AE14(ShWidget *w, s16 frame, s32 flip, s32 spin, s32 on) {
    RECT rect = D_800962C4;
    s32 power;

    if (on != 0) {
        power = (flip < 0 ? -flip : flip) + (spin < 0 ? -spin : spin);
        if (power >= 0x100) {
            power = 0xFF;
        }
        g_NextPrim = func_8008510C((u32 *)(w->unk4 + 0xC), g_NextPrim, 8, 16, 8, 112, frame, power * 100 / 255);
        LoadImage(&rect, D_8009FD18);
    } else {
        LoadImage(&rect, (u_long *)D_8009FCD8);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006AE14);
#endif

#ifdef NON_MATCHING
/* The points of the combo: new points of the rider (at 0x860, taken once) and
   500 for a landing at high speed; stopped by a fall */
void func_8006AF48(ShWidget *w, u8 *r, s16 hold) {
    s32 points, fast, fall;

    if (*(s32 *)(r + 0xD0) == 0) {
        D_80097D80 = 0;
    }
    points = *(s32 *)(r + RIDER_JUMP + 0x14);
    if (D_8009FE70 == -1 && *(s16 *)(r + RIDER_LAST_AIR) == 0 && *(s16 *)(r + 0xEE) != 0 &&
        *(s32 *)(r + 0x148) == -1 && *(s32 *)(r + RIDER_SPEED) >= D_80097D80) {
        points += 500;
        D_80097D80 = 0xE610;
    }
    *(s32 *)(r + RIDER_JUMP + 0x14) = 0;
    fast = *(s32 *)(r + RIDER_SPEED) > 0xE610 && *(s16 *)(r + RIDER_RAIL) == 3 ? -1 : 0;
    fall = *(s32 *)(r + RIDER_LAST_FALL) == 0 && *(s32 *)(r + RIDER_FALL) != 0 ? -1 : 0;
    g_NextPrim = func_80085824((u32 *)(w->unk4 + 0xC), g_NextPrim, hold, (s16)points, fast, fall, 250, 200);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006AF48);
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

#include "ovl/shared/s_comb_80072194.c"

#include "ovl/shared/Lines_Cross.c"

#include "ovl/shared/Lines_Cross16.c"

#include "ovl/shared/Rider_Bounce__bp.c"

#include "ovl/shared/Rider_SlideAlong__bp.c"

#include "ovl/shared/Race_ShowStart.c"

#include "ovl/shared/Rider_SetPose2.c"

INCLUDE_ASM("asm/ovl/bp/nonmatchings/bp", s_comb_80073AFC);

#include "ovl/shared/Rider_PoseAtEnd.c"

#include "ovl/shared/s_comb_80074230.c"

#include "ovl/shared/s_comb_80074240.c"

#include "ovl/shared/s_comb_800743F0.c"

#include "ovl/shared/s_comb_80074750.c"

#include "ovl/shared/RespawnSpots_Select.c"

#include "ovl/shared/RespawnSpots_Mirror.c"

#include "ovl/shared/RunRecord_Start2.c"

#include "ovl/shared/s_comb_80074F6C.c"

#include "ovl/shared/RunRecord_Save2.c"

#include "ovl/shared/RunRecord_Load2.c"

#include "ovl/shared/Rider_LeaveCourse2.c"

#include "ovl/shared/Rider_OffCourse2.c"

#include "ovl/shared/Rider_PutBack2.c"

#include "ovl/shared/Rider_WaitToPush2.c"

#include "ovl/shared/RacePads_Clear.c"

#include "ovl/shared/RacePads_Read.c"

#include "ovl/shared/RacePads_Swap.c"

#include "ovl/shared/s_bp_80073F74.c"

#include "ovl/shared/s_comb_80076088.c"

#include "ovl/shared/s_bp_800744DC.c"

#include "ovl/shared/s_bp_80074524.c"

#include "ovl/shared/s_comb_8007623C.c"

#include "ovl/shared/s_comb_800762C4.c"

#include "ovl/shared/s_comb_80076310.c"

#include "ovl/shared/s_bp_800746A0.c"

#include "ovl/shared/s_bp_800748B0.c"

#include "ovl/shared/s_comb_8007676C.c"

#include "ovl/shared/s_comb_800767C4.c"

#include "ovl/shared/s_comb_80076814.c"

#include "ovl/shared/s_comb_80076864.c"

#include "ovl/shared/s_comb_80076AEC.c"

#include "ovl/shared/s_comb_80076C2C.c"

#include "ovl/shared/s_comb_80076D68.c"

#include "ovl/shared/s_comb_80076EF8.c"

#include "ovl/shared/s_comb_80076F58.c"

#include "ovl/shared/s_comb_80076FA0.c"

#include "ovl/shared/s_comb_8007715C.c"

#include "ovl/shared/s_comb_8007735C.c"

#include "ovl/shared/s_comb_80077548.c"

#include "ovl/shared/s_comb_80077764.c"

#include "ovl/shared/s_comb_80077EE4.c"

#include "ovl/shared/s_comb_80078054.c"

#include "ovl/shared/s_bp_800766E4.c"

#include "ovl/shared/s_comb_80078560.c"

void s_comb_8007891C(s32 demo) {
}

#include "ovl/shared/s_comb_80078924.c"

#include "ovl/shared/s_comb_80078A7C.c"

#include "ovl/shared/s_comb_80078BFC.c"

#include "ovl/shared/s_comb_80078D80.c"

#include "ovl/shared/s_comb_80078FAC.c"

#include "ovl/shared/s_comb_80079B90.c"

#include "ovl/shared/s_comb_80079BB8.c"

#include "ovl/shared/s_comb_80079C84.c"

#include "ovl/shared/s_comb_8007A0DC.c"

#include "ovl/shared/SnowSpray_Create.c"

#include "ovl/shared/SnowSpray_Add.c"

#include "ovl/shared/SnowSpray_Draw.c"

#include "ovl/shared/SnowSpray_Clear.c"

#include "ovl/shared/SnowSpray_Free.c"

#include "ovl/shared/s_comb_8007AC70.c"

#include "ovl/shared/s_comb_8007AF20.c"

#include "ovl/shared/s_comb_8007B0FC.c"

#include "ovl/shared/s_comb_8007B3A8.c"

#include "ovl/shared/s_comb_8007B5C0.c"

#include "ovl/shared/s_comb_8007BF24.c"

#include "ovl/shared/s_comb_8007C2FC.c"

#include "ovl/shared/s_comb_8007C550.c"

#include "ovl/shared/s_comb_8007C8E8.c"

#include "ovl/shared/s_comb_8007CD1C.c"

#include "ovl/shared/s_comb_8007D65C.c"

#include "ovl/shared/s_comb_8007D780.c"

#include "ovl/shared/s_comb_8007D96C.c"

#include "ovl/shared/s_comb_8007DBB8.c"

#include "ovl/shared/s_comb_8007DCE0.c"

#include "ovl/shared/s_comb_8007DD6C.c"

#include "ovl/shared/s_comb_8007DE04.c"

#include "ovl/shared/s_comb_8007DE98.c"

#include "ovl/shared/BoardSound_Start.c"

#include "ovl/shared/BoardSound_Stop.c"

#include "ovl/shared/BoardSound_Update.c"

#include "ovl/shared/FadeSound_Start.c"

#include "ovl/shared/FadeSound_Update.c"

#include "ovl/shared/FadeSound_Stop.c"

#include "ovl/shared/s_comb_8007E960.c"

#include "ovl/shared/Track_Set.c"

#include "ovl/shared/Computer_PressButtons.c"

#include "ovl/shared/Track_Point.c"

#include "ovl/shared/Track_Direction.c"

#include "ovl/shared/s_comb_8007F2D4.c"

#include "ovl/shared/s_comb_8007FAB8.c"

#include "ovl/shared/s_comb_80080068.c"

#include "ovl/shared/s_comb_800800B8.c"

#include "ovl/shared/s_comb_80080770.c"

#include "ovl/shared/s_comb_800807B4.c"

#include "ovl/shared/s_comb_80080808.c"

#include "ovl/shared/s_comb_800808C8.c"

#include "ovl/shared/s_comb_80080938.c"

#include "ovl/shared/s_comb_800809F4.c"

#include "ovl/shared/s_comb_80080AB0.c"

#include "ovl/shared/s_comb_80080D78.c"

#include "ovl/shared/s_comb_80080FD8.c"

#include "ovl/shared/s_comb_800810C4.c"

#include "ovl/shared/s_comb_80081184.c"

#include "ovl/shared/s_comb_80081270.c"

#include "ovl/shared/s_bp_8007F4C8.c"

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

extern BpSteps D_80096F4C;
extern BpNames D_80096F88;
extern s16 D_8009D5E8[10][3]; /* the (up to 3) buttons of each trick, -1 = none */
extern s32 D_8009D624;        /* counts for the pulse of the points */
extern s16 D_8009F700;        /* counts for the blinking buttons, 0 to 9 */
extern s16 D_8009F704;        /* frame of the demonstration shown last */
extern s16 D_8009F708;        /* frames with full power */
extern s32 D_8009F70C;        /* points of the combo */
extern s32 D_8009F710;        /* frames, for the size of the sign */
extern s32 D_8009F714;        /* its colour */
extern s32 D_8009F718;        /* tricks of the combo after the first */
extern s32 D_8009F71C;        /* frames to the next sound */
extern void Sound_PlayEffect();
extern int strlen();

#ifdef NON_MATCHING
/* Start the combo from nothing */
void func_800850DC(void) {
    D_8009F70C = 0;
    D_8009F710 = 0;
    D_8009F714 = 0;
    D_8009F718 = 0;
    D_8009F71C = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800850DC);
#endif

#ifdef NON_MATCHING
u32 *func_80085D60(u32 *ot, u32 *p, s32 x, s32 y, s16 power);
u32 *func_80086008();
u32 *func_80086108();
u32 *func_800861F4(u32 *ot, u32 *p, s32 x, s32 y, s16 button);
u32 *func_800864A4(u32 *ot, u32 *p, s16 x, s16 y, s16 trick);
u32 *func_80086634(u32 *ot, u32 *p, s16 x, s16 y, s16 trick);
u32 *func_80086B3C(u32 *ot, u32 *p, u8 *text, s16 x, s16 y);

#include "ovl/shared/panel_sprite.h"

/* The whole panel at (x, y), the bar at (bx, by), for a frame of the
   demonstration */
u32 *func_8008510C(u32 *ot, u32 *p, s16 x, s16 y, s16 bx, s16 by, s16 frame, s16 power) {
    BpSteps t = D_80096F4C;
    s32 i, n;

    for (i = 0; i < 10; i++) {
        if (frame == t.e[i].from && D_8009F704 == frame - 1) {
            Sound_PlayEffect(0x14, 0x7F);
            break;
        }
    }
    for (i = 0; i < 10; i++) {
        if (frame >= t.e[i].from && frame <= t.e[i].to) {
            p = func_800864A4(ot, p, x, y, t.e[i].trick);
            p = _panel_page(ot, p, GetTPage(0, 0, 0x140, 0x100));
            break;
        }
    }
    p = func_80085D60(ot, p, bx, by, power);
    for (i = 0; i < 10; i++) {
        if (frame >= t.e[i].from && frame <= t.e[i].to) {
            p = func_80086634(ot, p, (s16)(x + 4), (s16)(y + 0x4E), t.e[i].trick);
        }
    }
    p = func_80086008(ot, p, x, y);
    for (i = 0; i < 10; i++) {
        if (frame >= t.e[i].from && frame <= t.e[i].to) {
            for (n = 0; n < 3; n++) {
                if ((i >= 2 && i <= 6) || i == 9 || D_8009F700 < 5) { /* held, or blinking */
                    p = func_800861F4(ot, p, x, y, D_8009D5E8[i][n]);
                }
            }
        }
    }
    p = _panel_page(ot, p, GetTPage(0, 0, 0x140, 0));
    p = func_80086108(ot, p, x, y);
    p = _panel_page(ot, p, GetTPage(1, 0, 0x140, 0));
    if (++D_8009F700 >= 10) {
        D_8009F700 = 0;
    }
    D_8009F704 = frame;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008510C);
#endif

#ifdef NON_MATCHING
/* Count the combo (if the game is not held) and draw its sign around (x, y).
   points: of the trick just landed, 300 or more count. They run out by 5 a
   frame, except while `fast`, and `fall` ends the combo. */
u32 *func_80085824(u32 *ot, u32 *p, s16 hold, s16 points, s16 fast, s16 fall, s16 x, s16 y) {
    POLY_GT4 *g = (POLY_GT4 *)p;
    s32 size, colour, a, b, w, h;

    if (hold == 0) {
        if (points >= 300) {
            if (D_8009F70C != 0) {
                if (++D_8009F718 >= 15) {
                    D_8009F718 = 14;
                }
                D_8009F70C += points - 300 + (D_8009F718 * 10 + 10) * 5;
            } else {
                D_8009F718 = 0;
                D_8009F70C = points - 300;
            }
        }
        if (fast != 0) {
            D_8009F70C += 5;
        }
        if (fall != 0) {
            D_8009F718 = 0;
            D_8009F70C = 0;
        }
        if (D_8009F70C != 0) {
            D_8009F70C -= 5;
            if (D_8009F70C < 0) {
                D_8009F70C = 0;
            }
            if (++D_8009F710 == 100) {
                D_8009F710 = 0;
                D_8009F714++;
            }
            if (D_8009F71C >= 6) {
                Sound_PlayEffect(0x13, 0x7F);
                D_8009F71C = 0;
            }
            D_8009F71C++;
        }
    }
    D_8009D624 = (D_8009D624 + 1) % 768;
    a = D_8009D624 % 32 - 16;
    b = D_8009D624 % 24 - 12;
    size = D_8009F710 * 3 + 80;
    w = size * 64 / 250 * ((a < 0 ? -a : a) + 48) / 48;
    h = size * 24 / 250 * ((b < 0 ? -b : b) + 48) / 48;

    setPolyGT4(g);
    g->tpage = GetTPage(0, 0, 0x140, 0x90);
    g->clut = 0x753A;
    g->u0 = 0x80, g->v0 = 0x90;
    g->u1 = 0xBF, g->v1 = 0x90;
    g->u2 = 0x80, g->v2 = 0xA7;
    g->u3 = 0xBF, g->v3 = 0xA7;
    colour = D_8009F714 % 6 + 1;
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
INCLUDE_ASM(OVL_ASM_DIR, func_80085824);
#endif

#ifdef NON_MATCHING
/* The power bar, 0 to 100; blinking when full */
u32 *func_80085D60(u32 *ot, u32 *p, s32 x, s32 y, s16 power) {
    POLY_G4 *g;
    s32 c;

    p = _panel_sprite(ot, p, x - 160, y - 24, 0x80, 0x80, 128, 16, 0x390, 0x1D4, 0);
    if (power != 0) {
        if (power == 100) {
            D_8009F708++;
        } else {
            D_8009F708 = 0;
        }
        g = (POLY_G4 *)p;
        setPolyG4(g);
        if (D_8009F708 != 0) {
            c = D_8009F708 & 1 ? 0x80 : 0xC0;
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
INCLUDE_ASM(OVL_ASM_DIR, func_80085D60);
#endif

#ifdef NON_MATCHING
/* The lower part of the panel */
u32 *func_80086008(u32 *ot, u32 *p, s32 x, s32 y) {
    return _panel_sprite(ot, p, x - 160, y - 58, 0, 0x80, 128, 32, 0x320, 0x1D4, 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80086008);
#endif

#ifdef NON_MATCHING
/* The picture of the pad */
u32 *func_80086108(u32 *ot, u32 *p, s32 x, s32 y) {
    return _panel_sprite(ot, p, x - 160, y - 120, 0, 0, 128, 96, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80086108);
#endif

#ifdef NON_MATCHING
/* Light up a button of the pad (-1 or 10 = none) */
u32 *func_800861F4(u32 *ot, u32 *p, s32 x, s32 y, s16 button) {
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
INCLUDE_ASM(OVL_ASM_DIR, func_800861F4);
#endif

#ifdef NON_MATCHING
/* The name of a trick, one line or two */
u32 *func_800864A4(u32 *ot, u32 *p, s16 x, s16 y, s16 trick) {
    BpNames names = D_80096F88;
    BpName *n = &names.e[trick];

    p = func_80086B3C(ot, p, (u8 *)n->line[0], (s16)(x + 4), (s16)(y + 64));
    if (n->line[1][0] != 0) {
        p = func_80086B3C(ot, p, (u8 *)n->line[1], (s16)(x + 4), (s16)(y + 76));
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800864A4);
#endif

#ifdef NON_MATCHING
/* The signs of a trick's buttons in a row, in the middle of the panel */
u32 *func_80086634(u32 *ot, u32 *p, s16 x, s16 y, s16 trick) {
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
        if (D_8009D5E8[trick][i] != -1) {
            width += icons[D_8009D5E8[trick][i]].a + (i != 2 ? 4 : 0);
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_8009D5E8[trick][i] != -1) {
            c = &icons[D_8009D5E8[trick][i]];
            p = _panel_sprite(ot, p, left + (128 - width) / 2 + x - 160, y - 120, c->u, c->v, c->a, c->b, c->cx, c->cy, 0);
            left += c->a + 4;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80086634);
#endif

#ifdef NON_MATCHING
/* Text in the small font, 8 x 12 a letter. A space leaves its packet unused. */
u32 *func_80086B3C(u32 *ot, u32 *p, u8 *text, s16 x, s16 y) {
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
INCLUDE_ASM(OVL_ASM_DIR, func_80086B3C);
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

#include "ovl/shared/s_comb_8008BAC8.c"

#include "ovl/shared/s_comb_8008C264.c"

#include "ovl/shared/s_comb_8008C29C.c"

#include "ovl/shared/s_comb_8008CEDC.c"

#include "ovl/shared/s_comb_8008D5B0.c"

#include "ovl/shared/s_comb_8008D91C.c"

#include "ovl/shared/s_comb_8008DB08.c"

#include "ovl/shared/s_comb_8008DECC.c"

#include "ovl/shared/s_comb_8008E988.c"

#include "ovl/shared/s_comb_8008EBB0.c"

#include "ovl/shared/s_comb_8008EE7C.c"

#include "ovl/shared/s_comb_8008F078.c"

#include "ovl/shared/s_comb_8008FE70.c"

#include "ovl/shared/s_comb_80090094.c"

#include "ovl/shared/s_comb_80090354.c"

#include "ovl/shared/s_comb_8009042C.c"

#include "ovl/shared/s_comb_80090750.c"

#include "ovl/shared/s_comb_80090920.c"

#include "ovl/shared/s_comb_80090DA4.c"

#include "ovl/shared/s_comb_800910E0.c"

#include "ovl/shared/s_comb_80091188.c"

#include "ovl/shared/s_comb_80091220.c"

#include "ovl/shared/s_comb_80091424.c"

#include "ovl/shared/s_comb_80091480.c"

#include "ovl/shared/s_comb_800915B0.c"

#include "ovl/shared/s_comb_80092084.c"

#include "ovl/shared/s_comb_800920FC.c"

#include "ovl/shared/s_comb_800922A8.c"

#include "ovl/shared/s_comb_80092DCC.c"

#include "ovl/shared/s_comb_80093894.c"

#include "ovl/shared/s_comb_80093F20.c"

#include "ovl/shared/s_comb_80094A30.c"

#include "ovl/shared/s_comb_80095448.c"

#include "ovl/shared/s_comb_80095510.c"

#include "ovl/shared/s_comb_80095520.c"

#include "ovl/shared/s_comb_80095530.c"

#include "ovl/shared/s_comb_80095588.c"

#include "ovl/shared/s_comb_800955F0.c"

#include "ovl/shared/s_comb_800956FC.c"

#include "ovl/shared/s_comb_80095AEC.c"

#include "ovl/shared/s_comb_80095C84.c"

#include "ovl/shared/s_comb_80095D20.c"

#include "ovl/shared/s_comb_80095E90.c"

#include "ovl/shared/s_comb_80095F24.c"

#include "ovl/shared/s_comb_80096070.c"

#include "ovl/shared/s_comb_800960E4.c"

#include "ovl/shared/s_comb_8009621C.c"

#include "ovl/shared/s_comb_8009624C.c"

#include "ovl/shared/s_comb_800962A0.c"

#include "ovl/shared/s_comb_80096410.c"

#include "ovl/shared/s_comb_80096580.c"

#include "ovl/shared/s_comb_800966A8.c"

#include "ovl/shared/RacePads_SetButtons.c"

#include "ovl/shared/s_comb_800968B4.c"

#include "ovl/shared/s_comb_80096CF4.c"

#include "ovl/shared/s_comb_80096D78.c"

#include "ovl/shared/s_comb_80096DE8.c"

#include "ovl/shared/Parts_Init.c"

#include "ovl/shared/Anim_SetPlace.c"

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
