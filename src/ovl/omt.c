#define OVL_OMT
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/omt/nonmatchings/omt"

extern void s_comb_8005AEA4(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_omt_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_omt_entry);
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

#include "ovl/shared/s_comb_8005F23C__omt.c"

#include "ovl/shared/Race_SetPlaces2.c"

#include "ovl/shared/Race_BumpRiders2.c"

#include "ovl/shared/Race_MeasureSpeeds2.c"

#include "ovl/shared/s_comb_8005FC1C.c"

#include "ovl/shared/Rider_Restart2.c"

#include "ovl/shared/Figure_PlaceAt.c"

#include "ovl/shared/Rider_PassCheckpoint2.c"

#include "ovl/shared/s_comb_800605A8__omt.c"

#include "ovl/shared/RaceSound_Pause.c"

#include "ovl/shared/s_omt_8005F918.c"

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

#include "ovl/shared/s_bp_8006268C.c"

#include "ovl/shared/s_hp_80062EB0__omt.c"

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

INCLUDE_ASM("asm/ovl/omt/nonmatchings/omt", RaceSound_Load);

#include "ovl/shared/RaceSound_LoadFiles.c"

#include "ovl/shared/Figure_Play.c"

void s_comb_80065BA0(s32 demo) {
}

#include "ovl/shared/Board_SetSpeeds.c"

#include "ovl/shared/Rider_Move.c"

#include "ovl/shared/Rider_SaveState2.c"

#include "ovl/shared/Rider_LoadState2.c"

#include "ovl/shared/Rider_SetMatricesTilted.c"

#include "ovl/shared/Rider_PutOnGround.c"

#include "ovl/shared/Voices_AreSilent.c"

#include "ovl/shared/Speaker_Say.c"

INCLUDE_ASM("asm/ovl/omt/nonmatchings/omt", Rider_Cry2);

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

#include "ovl/shared/s_comb_8006B2D0.c"

#include "ovl/shared/s_comb_8006B370.c"

#include "ovl/shared/s_comb_8006B528.c"

#include "ovl/shared/s_comb_8006B920.c"

#include "ovl/shared/s_comb_8006BB20.c"

#include "ovl/shared/s_comb_8006BB5C.c"

#include "ovl/shared/s_comb_8006BC98.c"

#include "ovl/shared/s_comb_8006BCD4.c"

#include "ovl/shared/Rider_IsOnScreen2.c"

#include "ovl/shared/s_comb_8006BE3C.c"

#include "ovl/shared/s_free_8006CB5C.c"

#include "ovl/shared/s_comb_8006C2C8.c"

#include "ovl/shared/s_comb_8006C358.c"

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

#include "ovl/shared/s_comb_80072194.c"

#include "ovl/shared/Lines_Cross.c"

#include "ovl/shared/Lines_Cross16.c"

#include "ovl/shared/Rider_Bounce__omt.c"

#include "ovl/shared/Rider_SlideAlong__omt.c"

#include "ovl/shared/Race_ShowStart.c"

#include "ovl/shared/Rider_SetPose2.c"

INCLUDE_ASM("asm/ovl/omt/nonmatchings/omt", s_comb_80073AFC);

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

#include "ovl/shared/s_free_80076A04.c"

#include "ovl/shared/s_free_80076C9C.c"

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

#include "ovl/shared/s_comb_80078470.c"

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

#include "ovl/shared/s_omt_8008574C.c"

#include "ovl/shared/s_omt_80085878.c"

#include "ovl/shared/s_omt_80085AB4.c"

#include "ovl/shared/s_omt_80085D54.c"

#include "ovl/shared/BigAirRecords_Run.c"

#include "ovl/shared/BigAirRecords_Draw.c"

#include "ovl/shared/BigAirRecords_DrawTable.c"

#include "ovl/shared/Records_DrawRow.c"

#include "ovl/shared/BigAirRecords_DrawText.c"

#include "ovl/shared/Records_DrawPoints.c"

#include "ovl/shared/s_comb_8008BAC8__omt.c"

#include "ovl/shared/s_comb_8008C29C.c"

#include "ovl/shared/s_hp_8008A054.c"

#include "ovl/shared/s_hp_8008A470.c"

#include "ovl/shared/Records_DrawArrows.c"

#include "ovl/shared/s_comb_80086EF8.c"

#include "ovl/shared/s_comb_80087080.c"

#include "ovl/shared/s_comb_800871EC.c"

#include "ovl/shared/s_comb_800874E0.c"

#include "ovl/shared/s_comb_80088C78.c"

#include "ovl/shared/s_comb_80089310.c"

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
