/* generated: functions replaced by the runtime (port/native.txt) */
#include "main_funcs.h"

void ovr___main(CPU *c);
void f_800120F4(CPU *c) { FN_ENTER(0x800120F4); ovr___main(c); }
void ovr_main(CPU *c);
void f_800121B8(CPU *c) { FN_ENTER(0x800121B8); ovr_main(c); }
void ovr_System_Init(CPU *c);
void f_8001228C(CPU *c) { FN_ENTER(0x8001228C); ovr_System_Init(c); }
void ovr_System_Shut(CPU *c);
void f_80012378(CPU *c) { FN_ENTER(0x80012378); ovr_System_Shut(c); }
void ovr_Overlay_Load(CPU *c);
void f_800123F8(CPU *c) { FN_ENTER(0x800123F8); ovr_Overlay_Load(c); }
void ovr_Screen_KeepSettings(CPU *c);
void f_80012508(CPU *c) { FN_ENTER(0x80012508); ovr_Screen_KeepSettings(c); }
void ovr_Screen_RestoreSettings(CPU *c);
void f_8001263C(CPU *c) { FN_ENTER(0x8001263C); ovr_Screen_RestoreSettings(c); }
void ovr_Screen_SetSize(CPU *c);
void f_80012770(CPU *c) { FN_ENTER(0x80012770); ovr_Screen_SetSize(c); }
void ovr_Screen_InitBuffers(CPU *c);
void f_80012868(CPU *c) { FN_ENTER(0x80012868); ovr_Screen_InitBuffers(c); }
void ovr_Draw_Sprite(CPU *c);
void f_80012950(CPU *c) { FN_ENTER(0x80012950); ovr_Draw_Sprite(c); }
void ovr_Draw_SpriteRgb(CPU *c);
void f_800129E8(CPU *c) { FN_ENTER(0x800129E8); ovr_Draw_SpriteRgb(c); }
void ovr_Draw_Sprite16(CPU *c);
void f_80012AE8(CPU *c) { FN_ENTER(0x80012AE8); ovr_Draw_Sprite16(c); }
void ovr_Draw_TexturePage(CPU *c);
void f_80012B6C(CPU *c) { FN_ENTER(0x80012B6C); ovr_Draw_TexturePage(c); }
void ovr_Draw_Text(CPU *c);
void f_80012C30(CPU *c) { FN_ENTER(0x80012C30); ovr_Draw_Text(c); }
void ovr_Number_Draw(CPU *c);
void f_80012EA0(CPU *c) { FN_ENTER(0x80012EA0); ovr_Number_Draw(c); }
void ovr_Number_DrawRight(CPU *c);
void f_800130F0(CPU *c) { FN_ENTER(0x800130F0); ovr_Number_DrawRight(c); }
void ovr_Sprite_DrawTurned(CPU *c);
void f_80013340(CPU *c) { FN_ENTER(0x80013340); ovr_Sprite_DrawTurned(c); }
void ovr_Sprite_DrawSlanted(CPU *c);
void f_80013654(CPU *c) { FN_ENTER(0x80013654); ovr_Sprite_DrawSlanted(c); }
void ovr_Draw_SetOffset(CPU *c);
void f_800138D0(CPU *c) { FN_ENTER(0x800138D0); ovr_Draw_SetOffset(c); }
void ovr_Picture_Mirror8(CPU *c);
void f_800139C4(CPU *c) { FN_ENTER(0x800139C4); ovr_Picture_Mirror8(c); }
void ovr_Picture_Mirror4(CPU *c);
void f_80013A20(CPU *c) { FN_ENTER(0x80013A20); ovr_Picture_Mirror4(c); }
void ovr_File_InitTable(CPU *c);
void f_80013AA0(CPU *c) { FN_ENTER(0x80013AA0); ovr_File_InitTable(c); }
void ovr_File_Seek(CPU *c);
void f_80013B30(CPU *c) { FN_ENTER(0x80013B30); ovr_File_Seek(c); }
void ovr_File_Read(CPU *c);
void f_80013B60(CPU *c) { FN_ENTER(0x80013B60); ovr_File_Read(c); }
void ovr_File_SetDriveMode(CPU *c);
void f_80013C24(CPU *c) { FN_ENTER(0x80013C24); ovr_File_SetDriveMode(c); }
void ovr_File_UpdateQueue(CPU *c);
void f_80013C70(CPU *c) { FN_ENTER(0x80013C70); ovr_File_UpdateQueue(c); }
void ovr_File_StartRead(CPU *c);
void f_80013FB8(CPU *c) { FN_ENTER(0x80013FB8); ovr_File_StartRead(c); }
void ovr_File_OnSector(CPU *c);
void f_800140A0(CPU *c) { FN_ENTER(0x800140A0); ovr_File_OnSector(c); }
void ovr_LoadingScreen_Show(CPU *c);
void f_800142F0(CPU *c) { FN_ENTER(0x800142F0); ovr_LoadingScreen_Show(c); }
void ovr_LoadingScreen_Wait(CPU *c);
void f_80014388(CPU *c) { FN_ENTER(0x80014388); ovr_LoadingScreen_Wait(c); }
void ovr_LoadingScreen_ShowRound(CPU *c);
void f_800143E0(CPU *c) { FN_ENTER(0x800143E0); ovr_LoadingScreen_ShowRound(c); }
void ovr_LoadingScreen_InitBuffers(CPU *c);
void f_8001507C(CPU *c) { FN_ENTER(0x8001507C); ovr_LoadingScreen_InitBuffers(c); }
void ovr_ZoomText_Draw(CPU *c);
void f_8001514C(CPU *c) { FN_ENTER(0x8001514C); ovr_ZoomText_Draw(c); }
void ovr_LoadingScreen_ShowPicture(CPU *c);
void f_80015508(CPU *c) { FN_ENTER(0x80015508); ovr_LoadingScreen_ShowPicture(c); }
void ovr_LoadScreen_ShowRandom(CPU *c);
void f_8001579C(CPU *c) { FN_ENTER(0x8001579C); ovr_LoadScreen_ShowRandom(c); }
void ovr_Sound_Init(CPU *c);
void f_80015814(CPU *c) { FN_ENTER(0x80015814); ovr_Sound_Init(c); }
void ovr_Sound_LoadFromMemory(CPU *c);
void f_80015948(CPU *c) { FN_ENTER(0x80015948); ovr_Sound_LoadFromMemory(c); }
void ovr_Sound_PlayEffect(CPU *c);
void f_80015B70(CPU *c) { FN_ENTER(0x80015B70); ovr_Sound_PlayEffect(c); }
void ovr_Sound_PlayEffectOn(CPU *c);
void f_80015C8C(CPU *c) { FN_ENTER(0x80015C8C); ovr_Sound_PlayEffectOn(c); }
void ovr_Sound_SetVoiceVolume(CPU *c);
void f_80015D84(CPU *c) { FN_ENTER(0x80015D84); ovr_Sound_SetVoiceVolume(c); }
void ovr_Sound_PlayPhraseOn(CPU *c);
void f_80015E18(CPU *c) { FN_ENTER(0x80015E18); ovr_Sound_PlayPhraseOn(c); }
void ovr_Sound_SetVolumes(CPU *c);
void f_80015EC8(CPU *c) { FN_ENTER(0x80015EC8); ovr_Sound_SetVolumes(c); }
void ovr_Sound_SetPaused(CPU *c);
void f_80015F68(CPU *c) { FN_ENTER(0x80015F68); ovr_Sound_SetPaused(c); }
void ovr_Sound_ClearPaused(CPU *c);
void f_80015F98(CPU *c) { FN_ENTER(0x80015F98); ovr_Sound_ClearPaused(c); }
void ovr_Sound_PrepareLoad(CPU *c);
void f_80015FC8(CPU *c) { FN_ENTER(0x80015FC8); ovr_Sound_PrepareLoad(c); }
void ovr_Sound_StartLoad(CPU *c);
void f_80016010(CPU *c) { FN_ENTER(0x80016010); ovr_Sound_StartLoad(c); }
void ovr_Sound_IsLoading(CPU *c);
void f_80016220(CPU *c) { FN_ENTER(0x80016220); ovr_Sound_IsLoading(c); }
void ovr_Sound_ReadNextFile(CPU *c);
void f_80016278(CPU *c) { FN_ENTER(0x80016278); ovr_Sound_ReadNextFile(c); }
void ovr_Sound_OnSector(CPU *c);
void f_80016354(CPU *c) { FN_ENTER(0x80016354); ovr_Sound_OnSector(c); }
void ovr_Speech_Clear(CPU *c);
void f_800166A4(CPU *c) { FN_ENTER(0x800166A4); ovr_Speech_Clear(c); }
void ovr_Speech_Say(CPU *c);
void f_800166DC(CPU *c) { FN_ENTER(0x800166DC); ovr_Speech_Say(c); }
void ovr_Speech_Update(CPU *c);
void f_80016748(CPU *c) { FN_ENTER(0x80016748); ovr_Speech_Update(c); }
void ovr_SoundQueue_Clear(CPU *c);
void f_80016804(CPU *c) { FN_ENTER(0x80016804); ovr_SoundQueue_Clear(c); }
void ovr_SoundQueue_AddEffect(CPU *c);
void f_80016860(CPU *c) { FN_ENTER(0x80016860); ovr_SoundQueue_AddEffect(c); }
void ovr_SoundQueue_AddEffectPitched(CPU *c);
void f_80016928(CPU *c) { FN_ENTER(0x80016928); ovr_SoundQueue_AddEffectPitched(c); }
void ovr_SoundQueue_AddPhrase(CPU *c);
void f_80016A24(CPU *c) { FN_ENTER(0x80016A24); ovr_SoundQueue_AddPhrase(c); }
void ovr_SoundQueue_Play(CPU *c);
void f_80016AEC(CPU *c) { FN_ENTER(0x80016AEC); ovr_SoundQueue_Play(c); }
void ovr_Music_FindTunes(CPU *c);
void f_80016EE4(CPU *c) { FN_ENTER(0x80016EE4); ovr_Music_FindTunes(c); }
void ovr_Music_SeekTune(CPU *c);
void f_80017044(CPU *c) { FN_ENTER(0x80017044); ovr_Music_SeekTune(c); }
void ovr_Music_Play(CPU *c);
void f_80017074(CPU *c) { FN_ENTER(0x80017074); ovr_Music_Play(c); }
void ovr_Music_Stop(CPU *c);
void f_8001728C(CPU *c) { FN_ENTER(0x8001728C); ovr_Music_Stop(c); }
void ovr_Music_Pause(CPU *c);
void f_800172B8(CPU *c) { FN_ENTER(0x800172B8); ovr_Music_Pause(c); }
void ovr_Music_Resume(CPU *c);
void f_800173C0(CPU *c) { FN_ENTER(0x800173C0); ovr_Music_Resume(c); }
void ovr_Music_FadeOut(CPU *c);
void f_8001742C(CPU *c) { FN_ENTER(0x8001742C); ovr_Music_FadeOut(c); }
void ovr_Music_OnReport(CPU *c);
void f_80017470(CPU *c) { FN_ENTER(0x80017470); ovr_Music_OnReport(c); }
void ovr_Card_Init(CPU *c);
void f_8001787C(CPU *c) { FN_ENTER(0x8001787C); ovr_Card_Init(c); }
void ovr_Card_Stop(CPU *c);
void f_800178AC(CPU *c) { FN_ENTER(0x800178AC); ovr_Card_Stop(c); }
void ovr_Card_OpenEvents(CPU *c);
void f_800178CC(CPU *c) { FN_ENTER(0x800178CC); ovr_Card_OpenEvents(c); }
void ovr_Card_CloseEvents(CPU *c);
void f_80017A00(CPU *c) { FN_ENTER(0x80017A00); ovr_Card_CloseEvents(c); }
void ovr_Card_WaitEvent(CPU *c);
void f_80017A58(CPU *c) { FN_ENTER(0x80017A58); ovr_Card_WaitEvent(c); }
void ovr_Card_TestEvents(CPU *c);
void f_80017AC0(CPU *c) { FN_ENTER(0x80017AC0); ovr_Card_TestEvents(c); }
void ovr_Card_ClearEvents(CPU *c);
void f_80017B18(CPU *c) { FN_ENTER(0x80017B18); ovr_Card_ClearEvents(c); }
void ovr_Card_Check(CPU *c);
void f_80017B64(CPU *c) { FN_ENTER(0x80017B64); ovr_Card_Check(c); }
void ovr_Card_CheckFormat(CPU *c);
void f_80017CFC(CPU *c) { FN_ENTER(0x80017CFC); ovr_Card_CheckFormat(c); }
void ovr_Card_Format(CPU *c);
void f_80017DE8(CPU *c) { FN_ENTER(0x80017DE8); ovr_Card_Format(c); }
void ovr_Card_MakeHeader(CPU *c);
void f_80018044(CPU *c) { FN_ENTER(0x80018044); ovr_Card_MakeHeader(c); }
void ovr_Card_OpenForWriting(CPU *c);
void f_80018150(CPU *c) { FN_ENTER(0x80018150); ovr_Card_OpenForWriting(c); }
void ovr_Card_Checksum(CPU *c);
void f_800181D4(CPU *c) { FN_ENTER(0x800181D4); ovr_Card_Checksum(c); }
void ovr_AutoSave_Start(CPU *c);
void f_80018230(CPU *c) { FN_ENTER(0x80018230); ovr_AutoSave_Start(c); }
void ovr_AutoSave_Stop(CPU *c);
void f_80018264(CPU *c) { FN_ENTER(0x80018264); ovr_AutoSave_Stop(c); }
void ovr_AutoSave_Run(CPU *c);
void f_8001827C(CPU *c) { FN_ENTER(0x8001827C); ovr_AutoSave_Run(c); }
void ovr_Screen_DrawBlack(CPU *c);
void f_80018604(CPU *c) { FN_ENTER(0x80018604); ovr_Screen_DrawBlack(c); }
void ovr_Save_Find(CPU *c);
void f_80018678(CPU *c) { FN_ENTER(0x80018678); ovr_Save_Find(c); }
void ovr_Save_CheckHeader(CPU *c);
void f_80018768(CPU *c) { FN_ENTER(0x80018768); ovr_Save_CheckHeader(c); }
void ovr_Save_Write(CPU *c);
void f_80018808(CPU *c) { FN_ENTER(0x80018808); ovr_Save_Write(c); }
void ovr_Save_OpenFile(CPU *c);
void f_80018968(CPU *c) { FN_ENTER(0x80018968); ovr_Save_OpenFile(c); }
void ovr_Save_Pack(CPU *c);
void f_80018CC0(CPU *c) { FN_ENTER(0x80018CC0); ovr_Save_Pack(c); }
void ovr_Save_Load(CPU *c);
void f_80018F44(CPU *c) { FN_ENTER(0x80018F44); ovr_Save_Load(c); }
void ovr_Save_Check(CPU *c);
void f_80019058(CPU *c) { FN_ENTER(0x80019058); ovr_Save_Check(c); }
void ovr_Save_Unpack(CPU *c);
void f_80019154(CPU *c) { FN_ENTER(0x80019154); ovr_Save_Unpack(c); }
void ovr_ChampSave_Load(CPU *c);
void f_80019428(CPU *c) { FN_ENTER(0x80019428); ovr_ChampSave_Load(c); }
void ovr_ChampSave_Check(CPU *c);
void f_80019530(CPU *c) { FN_ENTER(0x80019530); ovr_ChampSave_Check(c); }
void ovr_ChampSave_Unpack(CPU *c);
void f_800195F8(CPU *c) { FN_ENTER(0x800195F8); ovr_ChampSave_Unpack(c); }
void ovr_GhostSave_Write(CPU *c);
void f_80019748(CPU *c) { FN_ENTER(0x80019748); ovr_GhostSave_Write(c); }
void ovr_GhostSave_OpenFile(CPU *c);
void f_80019920(CPU *c) { FN_ENTER(0x80019920); ovr_GhostSave_OpenFile(c); }
void ovr_Memory_Copy(CPU *c);
void f_8001A3DC(CPU *c) { FN_ENTER(0x8001A3DC); ovr_Memory_Copy(c); }
void ovr_GhostSave_List(CPU *c);
void f_8001A410(CPU *c) { FN_ENTER(0x8001A410); ovr_GhostSave_List(c); }
void ovr_GhostSave_ReadInfo(CPU *c);
void f_8001A4D4(CPU *c) { FN_ENTER(0x8001A4D4); ovr_GhostSave_ReadInfo(c); }
void ovr_GhostSave_Check(CPU *c);
void f_8001A608(CPU *c) { FN_ENTER(0x8001A608); ovr_GhostSave_Check(c); }
void ovr_GhostSave_Load(CPU *c);
void f_8001A6B8(CPU *c) { FN_ENTER(0x8001A6B8); ovr_GhostSave_Load(c); }
void ovr_BoardSave_Write(CPU *c);
void f_8001A900(CPU *c) { FN_ENTER(0x8001A900); ovr_BoardSave_Write(c); }
void ovr_BoardSave_OpenFile(CPU *c);
void f_8001AAD0(CPU *c) { FN_ENTER(0x8001AAD0); ovr_BoardSave_OpenFile(c); }
void ovr_BoardSave_Pack(CPU *c);
void f_8001ADC8(CPU *c) { FN_ENTER(0x8001ADC8); ovr_BoardSave_Pack(c); }
void ovr_BoardSave_List(CPU *c);
void f_8001AE14(CPU *c) { FN_ENTER(0x8001AE14); ovr_BoardSave_List(c); }
void ovr_BoardSave_ReadKind(CPU *c);
void f_8001AEE0(CPU *c) { FN_ENTER(0x8001AEE0); ovr_BoardSave_ReadKind(c); }
void ovr_BoardSave_Load(CPU *c);
void f_8001AFD0(CPU *c) { FN_ENTER(0x8001AFD0); ovr_BoardSave_Load(c); }
void ovr_BoardSave_Check(CPU *c);
void f_8001B1AC(CPU *c) { FN_ENTER(0x8001B1AC); ovr_BoardSave_Check(c); }
void ovr_Pad_Init(CPU *c);
void f_8001B228(CPU *c) { FN_ENTER(0x8001B228); ovr_Pad_Init(c); }
void ovr_Pad_Read(CPU *c);
void f_8001B320(CPU *c) { FN_ENTER(0x8001B320); ovr_Pad_Read(c); }
void ovr_Pad_ClearShake(CPU *c);
void f_8001B59C(CPU *c) { FN_ENTER(0x8001B59C); ovr_Pad_ClearShake(c); }
void ovr_Pad_Shake(CPU *c);
void f_8001B5B4(CPU *c) { FN_ENTER(0x8001B5B4); ovr_Pad_Shake(c); }
void ovr_Pad_UpdateShake(CPU *c);
void f_8001B5D0(CPU *c) { FN_ENTER(0x8001B5D0); ovr_Pad_UpdateShake(c); }
void ovr_Pad_StopShake(CPU *c);
void f_8001B64C(CPU *c) { FN_ENTER(0x8001B64C); ovr_Pad_StopShake(c); }
void ovr_Pad_Calibrate(CPU *c);
void f_8001B6A8(CPU *c) { FN_ENTER(0x8001B6A8); ovr_Pad_Calibrate(c); }
void ovr_Link_Init(CPU *c);
void f_8001B9A4(CPU *c) { FN_ENTER(0x8001B9A4); ovr_Link_Init(c); }
void ovr_Link_Shut(CPU *c);
void f_8001BA78(CPU *c) { FN_ENTER(0x8001BA78); ovr_Link_Shut(c); }
void ovr_Link_Exchange(CPU *c);
void f_8001BAFC(CPU *c) { FN_ENTER(0x8001BAFC); ovr_Link_Exchange(c); }
void ovr_Link_SwapByte(CPU *c);
void f_8001BCB4(CPU *c) { FN_ENTER(0x8001BCB4); ovr_Link_SwapByte(c); }
void ovr_Link_Connect(CPU *c);
void f_8001BDD8(CPU *c) { FN_ENTER(0x8001BDD8); ovr_Link_Connect(c); }
void ovr_Link_Close(CPU *c);
void f_8001BF08(CPU *c) { FN_ENTER(0x8001BF08); ovr_Link_Close(c); }
void ovr_Link_OpenAsLeader(CPU *c);
void f_8001BF48(CPU *c) { FN_ENTER(0x8001BF48); ovr_Link_OpenAsLeader(c); }
void ovr_Link_OpenAsFollower(CPU *c);
void f_8001BFFC(CPU *c) { FN_ENTER(0x8001BFFC); ovr_Link_OpenAsFollower(c); }
void ovr_Link_CountDown(CPU *c);
void f_8001C068(CPU *c) { FN_ENTER(0x8001C068); ovr_Link_CountDown(c); }
void ovr_State_Clear(CPU *c);
void f_8001C0D4(CPU *c) { FN_ENTER(0x8001C0D4); ovr_State_Clear(c); }
void ovr_State_GoInit(CPU *c);
void f_8001C0F4(CPU *c) { FN_ENTER(0x8001C0F4); ovr_State_GoInit(c); }
void ovr_State_GoMainMenu(CPU *c);
void f_8001C130(CPU *c) { FN_ENTER(0x8001C130); ovr_State_GoMainMenu(c); }
void ovr_State_GoRaceMenu(CPU *c);
void f_8001C208(CPU *c) { FN_ENTER(0x8001C208); ovr_State_GoRaceMenu(c); }
void ovr_State_GoEnding(CPU *c);
void f_8001C3C4(CPU *c) { FN_ENTER(0x8001C3C4); ovr_State_GoEnding(c); }
void ovr_State_GoRace(CPU *c);
void f_8001C67C(CPU *c) { FN_ENTER(0x8001C67C); ovr_State_GoRace(c); }
void ovr_State_SetUpRace(CPU *c);
void f_8001C6EC(CPU *c) { FN_ENTER(0x8001C6EC); ovr_State_SetUpRace(c); }
void ovr_RaceFiles_LoadChamp(CPU *c);
void f_8001CC14(CPU *c) { FN_ENTER(0x8001CC14); ovr_RaceFiles_LoadChamp(c); }
void ovr_RaceFiles_LoadTwo(CPU *c);
void f_8001D0EC(CPU *c) { FN_ENTER(0x8001D0EC); ovr_RaceFiles_LoadTwo(c); }
void ovr_RaceFiles_Load(CPU *c);
void f_8001D5C8(CPU *c) { FN_ENTER(0x8001D5C8); ovr_RaceFiles_Load(c); }
void ovr_GhostRun_UseSetup(CPU *c);
void f_8001D8B4(CPU *c) { FN_ENTER(0x8001D8B4); ovr_GhostRun_UseSetup(c); }
void ovr_Demo_LoadNext(CPU *c);
void f_8001D968(CPU *c) { FN_ENTER(0x8001D968); ovr_Demo_LoadNext(c); }
void ovr_Records_FindTimePlace(CPU *c);
void f_8001DA98(CPU *c) { FN_ENTER(0x8001DA98); ovr_Records_FindTimePlace(c); }
void ovr_Records_FindPointsPlace(CPU *c);
void f_8001DAD4(CPU *c) { FN_ENTER(0x8001DAD4); ovr_Records_FindPointsPlace(c); }
void ovr_Mesh2D_Draw(CPU *c);
void f_8001DB10(CPU *c) { FN_ENTER(0x8001DB10); ovr_Mesh2D_Draw(c); }
void ovr_NameEntry_DrawCell(CPU *c);
void f_8001DD60(CPU *c) { FN_ENTER(0x8001DD60); ovr_NameEntry_DrawCell(c); }
void ovr_MenuBackground_Draw(CPU *c);
void f_8001DE20(CPU *c) { FN_ENTER(0x8001DE20); ovr_MenuBackground_Draw(c); }
void ovr_Draw_Panel(CPU *c);
void f_8001DFCC(CPU *c) { FN_ENTER(0x8001DFCC); ovr_Draw_Panel(c); }
void ovr_VsCounts_Clear(CPU *c);
void f_8001E414(CPU *c) { FN_ENTER(0x8001E414); ovr_VsCounts_Clear(c); }
void ovr_VsCounts_Add(CPU *c);
void f_8001E468(CPU *c) { FN_ENTER(0x8001E468); ovr_VsCounts_Add(c); }
void ovr_Screenshot_SetUp(CPU *c);
void f_8001E560(CPU *c) { FN_ENTER(0x8001E560); ovr_Screenshot_SetUp(c); }
void ovr_Screenshot_SaveNext(CPU *c);
void f_8001E5AC(CPU *c) { FN_ENTER(0x8001E5AC); ovr_Screenshot_SaveNext(c); }
void ovr_Screenshot_Save(CPU *c);
void f_8001E6F4(CPU *c) { FN_ENTER(0x8001E6F4); ovr_Screenshot_Save(c); }
void ovr_File_InitCd(CPU *c);
void f_8001E8C0(CPU *c) { FN_ENTER(0x8001E8C0); ovr_File_InitCd(c); }
void ovr_File_LoadTo(CPU *c);
void f_8001E8E0(CPU *c) { FN_ENTER(0x8001E8E0); ovr_File_LoadTo(c); }
void ovr_File_Load(CPU *c);
void f_8001E968(CPU *c) { FN_ENTER(0x8001E968); ovr_File_Load(c); }
void ovr_File_LoadPart(CPU *c);
void f_8001EA54(CPU *c) { FN_ENTER(0x8001EA54); ovr_File_LoadPart(c); }
void ovr_Image_LoadFile(CPU *c);
void f_8001EB28(CPU *c) { FN_ENTER(0x8001EB28); ovr_Image_LoadFile(c); }
void ovr_SpriteSheet_Set(CPU *c);
void f_8001EB94(CPU *c) { FN_ENTER(0x8001EB94); ovr_SpriteSheet_Set(c); }
void ovr_SpriteSheet_SetScreen(CPU *c);
void f_8001EC50(CPU *c) { FN_ENTER(0x8001EC50); ovr_SpriteSheet_SetScreen(c); }
void ovr_SpriteSheet_SetExtra(CPU *c);
void f_8001EC68(CPU *c) { FN_ENTER(0x8001EC68); ovr_SpriteSheet_SetExtra(c); }
void ovr_Image_LoadTim(CPU *c);
void f_8001EC78(CPU *c) { FN_ENTER(0x8001EC78); ovr_Image_LoadTim(c); }
void ovr_Image_LoadTimAt(CPU *c);
void f_8001ED74(CPU *c) { FN_ENTER(0x8001ED74); ovr_Image_LoadTimAt(c); }
void ovr_Image_Load(CPU *c);
void f_8001EEE0(CPU *c) { FN_ENTER(0x8001EEE0); ovr_Image_Load(c); }
void ovr_Image_LoadAt(CPU *c);
void f_8001EFE4(CPU *c) { FN_ENTER(0x8001EFE4); ovr_Image_LoadAt(c); }
void ovr_Heap_Init(CPU *c);
void f_8001F150(CPU *c) { FN_ENTER(0x8001F150); ovr_Heap_Init(c); }
void ovr_Heap_Alloc(CPU *c);
void f_8001F1A0(CPU *c) { FN_ENTER(0x8001F1A0); ovr_Heap_Alloc(c); }
void ovr_Heap_AllocHigh(CPU *c);
void f_8001F28C(CPU *c) { FN_ENTER(0x8001F28C); ovr_Heap_AllocHigh(c); }
void ovr_Heap_Free(CPU *c);
void f_8001F378(CPU *c) { FN_ENTER(0x8001F378); ovr_Heap_Free(c); }
void ovr_Heap_Resize(CPU *c);
void f_8001F4A8(CPU *c) { FN_ENTER(0x8001F4A8); ovr_Heap_Resize(c); }
void ovr_rsin(CPU *c);
void f_8001F5DC(CPU *c) { FN_ENTER(0x8001F5DC); ovr_rsin(c); }
void ovr_rcos(CPU *c);
void f_8001F6A8(CPU *c) { FN_ENTER(0x8001F6A8); ovr_rcos(c); }
void ovr_catan(CPU *c);
void f_8001F748(CPU *c) { FN_ENTER(0x8001F748); ovr_catan(c); }
void ovr_InitGeom(CPU *c);
void f_8001F824(CPU *c) { FN_ENTER(0x8001F824); ovr_InitGeom(c); }
void ovr_SquareRoot0(CPU *c);
void f_8001F8AC(CPU *c) { FN_ENTER(0x8001F8AC); ovr_SquareRoot0(c); }
void ovr_VectorNormal(CPU *c);
void f_8001F9DC(CPU *c) { FN_ENTER(0x8001F9DC); ovr_VectorNormal(c); }
void ovr_SquareRoot12(CPU *c);
void f_8001FBDC(CPU *c) { FN_ENTER(0x8001FBDC); ovr_SquareRoot12(c); }
void ovr_ApplyMatrixLV(CPU *c);
void f_8001FC7C(CPU *c) { FN_ENTER(0x8001FC7C); ovr_ApplyMatrixLV(c); }
void ovr_PushMatrix(CPU *c);
void f_8001FDDC(CPU *c) { FN_ENTER(0x8001FDDC); ovr_PushMatrix(c); }
void ovr_PopMatrix(CPU *c);
void f_8001FE7C(CPU *c) { FN_ENTER(0x8001FE7C); ovr_PopMatrix(c); }
void ovr_ApplyMatrixSV(CPU *c);
void f_8001FF1C(CPU *c) { FN_ENTER(0x8001FF1C); ovr_ApplyMatrixSV(c); }
void ovr_TransMatrix(CPU *c);
void f_8001FF7C(CPU *c) { FN_ENTER(0x8001FF7C); ovr_TransMatrix(c); }
void ovr_ScaleMatrix(CPU *c);
void f_8001FFAC(CPU *c) { FN_ENTER(0x8001FFAC); ovr_ScaleMatrix(c); }
void ovr_SetRotMatrix(CPU *c);
void f_800200DC(CPU *c) { FN_ENTER(0x800200DC); ovr_SetRotMatrix(c); }
void ovr_SetTransMatrix(CPU *c);
void f_8002010C(CPU *c) { FN_ENTER(0x8002010C); ovr_SetTransMatrix(c); }
void ovr_ReadGeomOffset(CPU *c);
void f_8002012C(CPU *c) { FN_ENTER(0x8002012C); ovr_ReadGeomOffset(c); }
void ovr_ReadGeomScreen(CPU *c);
void f_8002014C(CPU *c) { FN_ENTER(0x8002014C); ovr_ReadGeomScreen(c); }
void ovr_NormalColor(CPU *c);
void f_8002019C(CPU *c) { FN_ENTER(0x8002019C); ovr_NormalColor(c); }
void ovr_RotTransSV(CPU *c);
void f_8002033C(CPU *c) { FN_ENTER(0x8002033C); ovr_RotTransSV(c); }
void ovr_RotTransPers(CPU *c);
void f_8002043C(CPU *c) { FN_ENTER(0x8002043C); ovr_RotTransPers(c); }
void ovr_RotTransPers4(CPU *c);
void f_8002046C(CPU *c) { FN_ENTER(0x8002046C); ovr_RotTransPers4(c); }
void ovr_RotAverage4(CPU *c);
void f_800204EC(CPU *c) { FN_ENTER(0x800204EC); ovr_RotAverage4(c); }
void ovr_RotAverageNclip3(CPU *c);
void f_8002056C(CPU *c) { FN_ENTER(0x8002056C); ovr_RotAverageNclip3(c); }
void ovr_RotAverageNclip4(CPU *c);
void f_800205FC(CPU *c) { FN_ENTER(0x800205FC); ovr_RotAverageNclip4(c); }
void ovr_RotMatrix(CPU *c);
void f_800206AC(CPU *c) { FN_ENTER(0x800206AC); ovr_RotMatrix(c); }
void ovr_RotMatrixX(CPU *c);
void f_8002093C(CPU *c) { FN_ENTER(0x8002093C); ovr_RotMatrixX(c); }
void ovr_RotMatrixY(CPU *c);
void f_80020ADC(CPU *c) { FN_ENTER(0x80020ADC); ovr_RotMatrixY(c); }
void ovr_RotMatrixZ(CPU *c);
void f_80020C7C(CPU *c) { FN_ENTER(0x80020C7C); ovr_RotMatrixZ(c); }
void ovr_InitClip(CPU *c);
void f_80020E1C(CPU *c) { FN_ENTER(0x80020E1C); ovr_InitClip(c); }
void ovr_Clip3FP(CPU *c);
void f_80020F24(CPU *c) { FN_ENTER(0x80020F24); ovr_Clip3FP(c); }
void ovr_Clip3GP(CPU *c);
void f_80021C48(CPU *c) { FN_ENTER(0x80021C48); ovr_Clip3GP(c); }
void ovr_Clip3FTP(CPU *c);
void f_80022A18(CPU *c) { FN_ENTER(0x80022A18); ovr_Clip3FTP(c); }
void ovr_Clip3GTP(CPU *c);
void f_80023770(CPU *c) { FN_ENTER(0x80023770); ovr_Clip3GTP(c); }
void ovr_GsTMDdivTF3L(CPU *c);
void f_80024600(CPU *c) { FN_ENTER(0x80024600); ovr_GsTMDdivTF3L(c); }
void ovr_GsTMDdivTG3L(CPU *c);
void f_80024A48(CPU *c) { FN_ENTER(0x80024A48); ovr_GsTMDdivTG3L(c); }
void ovr_RCpolyFT3(CPU *c);
void f_80024CC0(CPU *c) { FN_ENTER(0x80024CC0); ovr_RCpolyFT3(c); }
void ovr_RCpolyGT3(CPU *c);
void f_800250C0(CPU *c) { FN_ENTER(0x800250C0); ovr_RCpolyGT3(c); }
void ovr_ratan2(CPU *c);
void f_80025560(CPU *c) { FN_ENTER(0x80025560); ovr_ratan2(c); }
void ovr_GsTMDfastNF3(CPU *c);
void f_80025780(CPU *c) { FN_ENTER(0x80025780); ovr_GsTMDfastNF3(c); }
void ovr_GsTMDfastNF4(CPU *c);
void f_80025C90(CPU *c) { FN_ENTER(0x80025C90); ovr_GsTMDfastNF4(c); }
void ovr_GsTMDfastF4L(CPU *c);
void f_80025F64(CPU *c) { FN_ENTER(0x80025F64); ovr_GsTMDfastF4L(c); }
void ovr_GsTMDfastNG3(CPU *c);
void f_80026260(CPU *c) { FN_ENTER(0x80026260); ovr_GsTMDfastNG3(c); }
void ovr_GsTMDfastNG4(CPU *c);
void f_80026810(CPU *c) { FN_ENTER(0x80026810); ovr_GsTMDfastNG4(c); }
void ovr_GsTMDfastG4L(CPU *c);
void f_80026B04(CPU *c) { FN_ENTER(0x80026B04); ovr_GsTMDfastG4L(c); }
void ovr_GsTMDfastTNF4(CPU *c);
void f_80026ED0(CPU *c) { FN_ENTER(0x80026ED0); ovr_GsTMDfastTNF4(c); }
void ovr_GsTMDfastTF4L(CPU *c);
void f_8002720C(CPU *c) { FN_ENTER(0x8002720C); ovr_GsTMDfastTF4L(c); }
void ovr_GsTMDfastTNG4(CPU *c);
void f_80027570(CPU *c) { FN_ENTER(0x80027570); ovr_GsTMDfastTNG4(c); }
void ovr_GsTMDfastTG4L(CPU *c);
void f_800278C4(CPU *c) { FN_ENTER(0x800278C4); ovr_GsTMDfastTG4L(c); }
void ovr_SetDefDrawEnv(CPU *c);
void f_80027E9C(CPU *c) { FN_ENTER(0x80027E9C); ovr_SetDefDrawEnv(c); }
void ovr_SetDefDispEnv(CPU *c);
void f_80027F6C(CPU *c) { FN_ENTER(0x80027F6C); ovr_SetDefDispEnv(c); }
void ovr_FntFlush(CPU *c);
void f_80028344(CPU *c) { FN_ENTER(0x80028344); ovr_FntFlush(c); }
void ovr_FntPrint(CPU *c);
void f_8002865C(CPU *c) { FN_ENTER(0x8002865C); ovr_FntPrint(c); }
void ovr_GetTPage(CPU *c);
void f_80028A3C(CPU *c) { FN_ENTER(0x80028A3C); ovr_GetTPage(c); }
void ovr_GetClut(CPU *c);
void f_80028B0C(CPU *c) { FN_ENTER(0x80028B0C); ovr_GetClut(c); }
void ovr_SetPolyFT4(CPU *c);
void f_80028DD4(CPU *c) { FN_ENTER(0x80028DD4); ovr_SetPolyFT4(c); }
void ovr_SetPolyGT4(CPU *c);
void f_80028DFC(CPU *c) { FN_ENTER(0x80028DFC); ovr_SetPolyGT4(c); }
void ovr_SetSprt(CPU *c);
void f_80028E38(CPU *c) { FN_ENTER(0x80028E38); ovr_SetSprt(c); }
void ovr_SetDrawTPage(CPU *c);
void f_80028F44(CPU *c) { FN_ENTER(0x80028F44); ovr_SetDrawTPage(c); }
void ovr_ResetGraph(CPU *c);
void f_80029328(CPU *c) { FN_ENTER(0x80029328); ovr_ResetGraph(c); }
void ovr_GetGraphType(CPU *c);
void f_800296D0(CPU *c) { FN_ENTER(0x800296D0); ovr_GetGraphType(c); }
void ovr_DrawSyncCallback(CPU *c);
void f_800296F0(CPU *c) { FN_ENTER(0x800296F0); ovr_DrawSyncCallback(c); }
void ovr_SetDispMask(CPU *c);
void f_8002974C(CPU *c) { FN_ENTER(0x8002974C); ovr_SetDispMask(c); }
void ovr_DrawSync(CPU *c);
void f_800297E8(CPU *c) { FN_ENTER(0x800297E8); ovr_DrawSync(c); }
void ovr_ClearImage(CPU *c);
void f_8002997C(CPU *c) { FN_ENTER(0x8002997C); ovr_ClearImage(c); }
void ovr_LoadImage(CPU *c);
void f_80029AAC(CPU *c) { FN_ENTER(0x80029AAC); ovr_LoadImage(c); }
void ovr_StoreImage(CPU *c);
void f_80029B10(CPU *c) { FN_ENTER(0x80029B10); ovr_StoreImage(c); }
void ovr_MoveImage(CPU *c);
void f_80029B74(CPU *c) { FN_ENTER(0x80029B74); ovr_MoveImage(c); }
void ovr_ClearOTag(CPU *c);
void f_80029C38(CPU *c) { FN_ENTER(0x80029C38); ovr_ClearOTag(c); }
void ovr_ClearOTagR(CPU *c);
void f_80029CF0(CPU *c) { FN_ENTER(0x80029CF0); ovr_ClearOTagR(c); }
void ovr_DrawPrim(CPU *c);
void f_80029D88(CPU *c) { FN_ENTER(0x80029D88); ovr_DrawPrim(c); }
void ovr_DrawOTag(CPU *c);
void f_80029DE8(CPU *c) { FN_ENTER(0x80029DE8); ovr_DrawOTag(c); }
void ovr_PutDrawEnv(CPU *c);
void f_80029E5C(CPU *c) { FN_ENTER(0x80029E5C); ovr_PutDrawEnv(c); }
void ovr_PutDispEnv(CPU *c);
void f_8002A0B4(CPU *c) { FN_ENTER(0x8002A0B4); ovr_PutDispEnv(c); }
void ovr_SetTexWindow(CPU *c);
void f_8002A5C4(CPU *c) { FN_ENTER(0x8002A5C4); ovr_SetTexWindow(c); }
void ovr_SetDrawArea(CPU *c);
void f_8002A600(CPU *c) { FN_ENTER(0x8002A600); ovr_SetDrawArea(c); }
void ovr_SetDrawOffset(CPU *c);
void f_8002A684(CPU *c) { FN_ENTER(0x8002A684); ovr_SetDrawOffset(c); }
void ovr_SetDrawMode(CPU *c);
void f_8002A6F4(CPU *c) { FN_ENTER(0x8002A6F4); ovr_SetDrawMode(c); }
void ovr_SetDrawEnv(CPU *c);
void f_8002A74C(CPU *c) { FN_ENTER(0x8002A74C); ovr_SetDrawEnv(c); }
void ovr_OpenTMD(CPU *c);
void f_8002C434(CPU *c) { FN_ENTER(0x8002C434); ovr_OpenTMD(c); }
void ovr_ReadTMD(CPU *c);
void f_8002C474(CPU *c) { FN_ENTER(0x8002C474); ovr_ReadTMD(c); }
void ovr_GsInitGraph(CPU *c);
void f_8002DB58(CPU *c) { FN_ENTER(0x8002DB58); ovr_GsInitGraph(c); }
void ovr_GsSortClear(CPU *c);
void f_8002E01C(CPU *c) { FN_ENTER(0x8002E01C); ovr_GsSortClear(c); }
void ovr_GsGetActiveBuff(CPU *c);
void f_8002E158(CPU *c) { FN_ENTER(0x8002E158); ovr_GsGetActiveBuff(c); }
void ovr_SetGeomOffset(CPU *c);
void f_8002E27C(CPU *c) { FN_ENTER(0x8002E27C); ovr_SetGeomOffset(c); }
void ovr_GsSetOffset(CPU *c);
void f_8002E32C(CPU *c) { FN_ENTER(0x8002E32C); ovr_GsSetOffset(c); }
void ovr_GsSetClip(CPU *c);
void f_8002E424(CPU *c) { FN_ENTER(0x8002E424); ovr_GsSetClip(c); }
void ovr_GsSwapDispBuff(CPU *c);
void f_8002E4A4(CPU *c) { FN_ENTER(0x8002E4A4); ovr_GsSwapDispBuff(c); }
void ovr_GsInitCoordinate2(CPU *c);
void f_8002E558(CPU *c) { FN_ENTER(0x8002E558); ovr_GsInitCoordinate2(c); }
void ovr_GsSetLsMatrix(CPU *c);
void f_8002E600(CPU *c) { FN_ENTER(0x8002E600); ovr_GsSetLsMatrix(c); }
void ovr_GsSetLightMatrix(CPU *c);
void f_8002E630(CPU *c) { FN_ENTER(0x8002E630); ovr_GsSetLightMatrix(c); }
void ovr_MulMatrix(CPU *c);
void f_8002EA50(CPU *c) { FN_ENTER(0x8002EA50); ovr_MulMatrix(c); }
void ovr_MulMatrix2(CPU *c);
void f_8002EB60(CPU *c) { FN_ENTER(0x8002EB60); ovr_MulMatrix2(c); }
void ovr_SetLightMatrix(CPU *c);
void f_8002EC70(CPU *c) { FN_ENTER(0x8002EC70); ovr_SetLightMatrix(c); }
void ovr_GsDefDispBuff(CPU *c);
void f_8002ECB0(CPU *c) { FN_ENTER(0x8002ECB0); ovr_GsDefDispBuff(c); }
void ovr_GsInit3D(CPU *c);
void f_8002ED50(CPU *c) { FN_ENTER(0x8002ED50); ovr_GsInit3D(c); }
void ovr_GsMapModelingData(CPU *c);
void f_8002EDC8(CPU *c) { FN_ENTER(0x8002EDC8); ovr_GsMapModelingData(c); }
void ovr_GsSetProjection(CPU *c);
void f_8002EE40(CPU *c) { FN_ENTER(0x8002EE40); ovr_GsSetProjection(c); }
void ovr_GsSetFlatLight(CPU *c);
void f_8002EE70(CPU *c) { FN_ENTER(0x8002EE70); ovr_GsSetFlatLight(c); }
void ovr_SetColorMatrix(CPU *c);
void f_8002F404(CPU *c) { FN_ENTER(0x8002F404); ovr_SetColorMatrix(c); }
void ovr_GsSetLightMode(CPU *c);
void f_8002F434(CPU *c) { FN_ENTER(0x8002F434); ovr_GsSetLightMode(c); }
void ovr_GsSetFogParam(CPU *c);
void f_8002F4C0(CPU *c) { FN_ENTER(0x8002F4C0); ovr_GsSetFogParam(c); }
void ovr_SetDQA(CPU *c);
void f_8002F608(CPU *c) { FN_ENTER(0x8002F608); ovr_SetDQA(c); }
void ovr_SetDQB(CPU *c);
void f_8002F614(CPU *c) { FN_ENTER(0x8002F614); ovr_SetDQB(c); }
void ovr_SetFarColor(CPU *c);
void f_8002F620(CPU *c) { FN_ENTER(0x8002F620); ovr_SetFarColor(c); }
void ovr_GsSetAmbient(CPU *c);
void f_8002F640(CPU *c) { FN_ENTER(0x8002F640); ovr_GsSetAmbient(c); }
void ovr_SetBackColor(CPU *c);
void f_8002F668(CPU *c) { FN_ENTER(0x8002F668); ovr_SetBackColor(c); }
void ovr_GsDrawOt(CPU *c);
void f_8002F688(CPU *c) { FN_ENTER(0x8002F688); ovr_GsDrawOt(c); }
void ovr_GsClearOt(CPU *c);
void f_8002F6AC(CPU *c) { FN_ENTER(0x8002F6AC); ovr_GsClearOt(c); }
void ovr_GsSetWorkBase(CPU *c);
void f_8002F750(CPU *c) { FN_ENTER(0x8002F750); ovr_GsSetWorkBase(c); }
void ovr_GsSetRefView2(CPU *c);
void f_8002F760(CPU *c) { FN_ENTER(0x8002F760); ovr_GsSetRefView2(c); }
void ovr_TransposeMatrix(CPU *c);
void f_8002FD08(CPU *c) { FN_ENTER(0x8002FD08); ovr_TransposeMatrix(c); }
void ovr_GsGetLw(CPU *c);
void f_8002FED4(CPU *c) { FN_ENTER(0x8002FED4); ovr_GsGetLw(c); }
void ovr_GsGetLs(CPU *c);
void f_80030198(CPU *c) { FN_ENTER(0x80030198); ovr_GsGetLs(c); }
void ovr_GsGetLws(CPU *c);
void f_8003046C(CPU *c) { FN_ENTER(0x8003046C); ovr_GsGetLws(c); }
void ovr_GsScaleScreen(CPU *c);
void f_8003078C(CPU *c) { FN_ENTER(0x8003078C); ovr_GsScaleScreen(c); }
void ovr_GsSetRefView2L(CPU *c);
void f_800308B4(CPU *c) { FN_ENTER(0x800308B4); ovr_GsSetRefView2L(c); }
void ovr_csqrt(CPU *c);
void f_80031014(CPU *c) { FN_ENTER(0x80031014); ovr_csqrt(c); }
void ovr_Lzc(CPU *c);
void f_800312A4(CPU *c) { FN_ENTER(0x800312A4); ovr_Lzc(c); }
void ovr_GsLinkObject3(CPU *c);
void f_800312C0(CPU *c) { FN_ENTER(0x800312C0); ovr_GsLinkObject3(c); }
void ovr_GsSortObject3(CPU *c);
void f_80031344(CPU *c) { FN_ENTER(0x80031344); ovr_GsSortObject3(c); }
void ovr_GsLinkObject4(CPU *c);
void f_8003278C(CPU *c) { FN_ENTER(0x8003278C); ovr_GsLinkObject4(c); }
void ovr_GsSortObject4(CPU *c);
void f_80032908(CPU *c) { FN_ENTER(0x80032908); ovr_GsSortObject4(c); }
void ovr_PadStop(CPU *c);
void f_8003BD40(CPU *c) { FN_ENTER(0x8003BD40); ovr_PadStop(c); }
void ovr_VSync(CPU *c);
void f_8003BD60(CPU *c) { FN_ENTER(0x8003BD60); ovr_VSync(c); }
void ovr_ResetCallback(CPU *c);
void f_8003BF44(CPU *c) { FN_ENTER(0x8003BF44); ovr_ResetCallback(c); }
void ovr_StopCallback(CPU *c);
void f_8003C038(CPU *c) { FN_ENTER(0x8003C038); ovr_StopCallback(c); }
void ovr_SetVideoMode(CPU *c);
void f_8003CA24(CPU *c) { FN_ENTER(0x8003CA24); ovr_SetVideoMode(c); }
void ovr__bu_init(CPU *c);
void f_8003CA7C(CPU *c) { FN_ENTER(0x8003CA7C); ovr__bu_init(c); }
void ovr_OpenEvent(CPU *c);
void f_8003CAAC(CPU *c) { FN_ENTER(0x8003CAAC); ovr_OpenEvent(c); }
void ovr_CloseEvent(CPU *c);
void f_8003CABC(CPU *c) { FN_ENTER(0x8003CABC); ovr_CloseEvent(c); }
void ovr_TestEvent(CPU *c);
void f_8003CACC(CPU *c) { FN_ENTER(0x8003CACC); ovr_TestEvent(c); }
void ovr_EnableEvent(CPU *c);
void f_8003CADC(CPU *c) { FN_ENTER(0x8003CADC); ovr_EnableEvent(c); }
void ovr_EnterCriticalSection(CPU *c);
void f_8003CB2C(CPU *c) { FN_ENTER(0x8003CB2C); ovr_EnterCriticalSection(c); }
void ovr_ExitCriticalSection(CPU *c);
void f_8003CB3C(CPU *c) { FN_ENTER(0x8003CB3C); ovr_ExitCriticalSection(c); }
void ovr_open(CPU *c);
void f_8003CB4C(CPU *c) { FN_ENTER(0x8003CB4C); ovr_open(c); }
void ovr_lseek(CPU *c);
void f_8003CB5C(CPU *c) { FN_ENTER(0x8003CB5C); ovr_lseek(c); }
void ovr_read(CPU *c);
void f_8003CB6C(CPU *c) { FN_ENTER(0x8003CB6C); ovr_read(c); }
void ovr_write(CPU *c);
void f_8003CB7C(CPU *c) { FN_ENTER(0x8003CB7C); ovr_write(c); }
void ovr_close(CPU *c);
void f_8003CB8C(CPU *c) { FN_ENTER(0x8003CB8C); ovr_close(c); }
void ovr_format(CPU *c);
void f_8003CB9C(CPU *c) { FN_ENTER(0x8003CB9C); ovr_format(c); }
void ovr_ChangeClearPAD(CPU *c);
void f_8003CBAC(CPU *c) { FN_ENTER(0x8003CBAC); ovr_ChangeClearPAD(c); }
void ovr_InitPAD(CPU *c);
void f_8003CC78(CPU *c) { FN_ENTER(0x8003CC78); ovr_InitPAD(c); }
void ovr_StartPAD(CPU *c);
void f_8003CD04(CPU *c) { FN_ENTER(0x8003CD04); ovr_StartPAD(c); }
void ovr_StopPAD(CPU *c);
void f_8003CD34(CPU *c) { FN_ENTER(0x8003CD34); ovr_StopPAD(c); }
void ovr_SendPAD(CPU *c);
void f_8003CFB4(CPU *c) { FN_ENTER(0x8003CFB4); ovr_SendPAD(c); }
void ovr_AddCOMB(CPU *c);
void f_8003D0D4(CPU *c) { FN_ENTER(0x8003D0D4); ovr_AddCOMB(c); }
void ovr_DelCOMB(CPU *c);
void f_8003D10C(CPU *c) { FN_ENTER(0x8003D10C); ovr_DelCOMB(c); }
void ovr_Comb_Control(CPU *c);
void f_8003D714(CPU *c) { FN_ENTER(0x8003D714); ovr_Comb_Control(c); }
void ovr_SpuStart(CPU *c);
void f_8003E428(CPU *c) { FN_ENTER(0x8003E428); ovr_SpuStart(c); }
void ovr_SpuInit(CPU *c);
void f_8003F074(CPU *c) { FN_ENTER(0x8003F074); ovr_SpuInit(c); }
void ovr_SpuQuit(CPU *c);
void f_8003F094(CPU *c) { FN_ENTER(0x8003F094); ovr_SpuQuit(c); }
void ovr_SpuSetMute(CPU *c);
void f_8003F120(CPU *c) { FN_ENTER(0x8003F120); ovr_SpuSetMute(c); }
void ovr_SpuSetNoiseVoice(CPU *c);
void f_8003F178(CPU *c) { FN_ENTER(0x8003F178); ovr_SpuSetNoiseVoice(c); }
void ovr_SpuSetNoiseClock(CPU *c);
void f_8003F3A4(CPU *c) { FN_ENTER(0x8003F3A4); ovr_SpuSetNoiseClock(c); }
void ovr_SpuSetKey(CPU *c);
void f_8003F3F4(CPU *c) { FN_ENTER(0x8003F3F4); ovr_SpuSetKey(c); }
void ovr_SpuSetKeyOnWithAttr(CPU *c);
void f_8003F5F0(CPU *c) { FN_ENTER(0x8003F5F0); ovr_SpuSetKeyOnWithAttr(c); }
void ovr_SpuGetKeyStatus(CPU *c);
void f_8003F624(CPU *c) { FN_ENTER(0x8003F624); ovr_SpuGetKeyStatus(c); }
void ovr_SpuWrite(CPU *c);
void f_8003F6B8(CPU *c) { FN_ENTER(0x8003F6B8); ovr_SpuWrite(c); }
void ovr_SpuSetTransferStartAddr(CPU *c);
void f_8003F718(CPU *c) { FN_ENTER(0x8003F718); ovr_SpuSetTransferStartAddr(c); }
void ovr_SpuSetTransferMode(CPU *c);
void f_8003F770(CPU *c) { FN_ENTER(0x8003F770); ovr_SpuSetTransferMode(c); }
void ovr_SpuWritePartly(CPU *c);
void f_8003F7A4(CPU *c) { FN_ENTER(0x8003F7A4); ovr_SpuWritePartly(c); }
void ovr_SpuIsTransferCompleted(CPU *c);
void f_8003F830(CPU *c) { FN_ENTER(0x8003F830); ovr_SpuIsTransferCompleted(c); }
void ovr_SpuSetCommonAttr(CPU *c);
void f_8003F8D8(CPU *c) { FN_ENTER(0x8003F8D8); ovr_SpuSetCommonAttr(c); }
void ovr_SpuSetVoiceAttr(CPU *c);
void f_8003FC6C(CPU *c) { FN_ENTER(0x8003FC6C); ovr_SpuSetVoiceAttr(c); }
void ovr_CdInit(CPU *c);
void f_80040580(CPU *c) { FN_ENTER(0x80040580); ovr_CdInit(c); }
void ovr_CdFlush(CPU *c);
void f_80040734(CPU *c) { FN_ENTER(0x80040734); ovr_CdFlush(c); }
void ovr_CdSync(CPU *c);
void f_800407D4(CPU *c) { FN_ENTER(0x800407D4); ovr_CdSync(c); }
void ovr_CdSyncCallback(CPU *c);
void f_80040814(CPU *c) { FN_ENTER(0x80040814); ovr_CdSyncCallback(c); }
void ovr_CdReadyCallback(CPU *c);
void f_8004082C(CPU *c) { FN_ENTER(0x8004082C); ovr_CdReadyCallback(c); }
void ovr_CdControl(CPU *c);
void f_80040844(CPU *c) { FN_ENTER(0x80040844); ovr_CdControl(c); }
void ovr_CdControlF(CPU *c);
void f_8004097C(CPU *c) { FN_ENTER(0x8004097C); ovr_CdControlF(c); }
void ovr_CdControlB(CPU *c);
void f_80040AA8(CPU *c) { FN_ENTER(0x80040AA8); ovr_CdControlB(c); }
void ovr_CdMix(CPU *c);
void f_80040BEC(CPU *c) { FN_ENTER(0x80040BEC); ovr_CdMix(c); }
void ovr_CdGetSector(CPU *c);
void f_80040C0C(CPU *c) { FN_ENTER(0x80040C0C); ovr_CdGetSector(c); }
void ovr_CdIntToPos(CPU *c);
void f_80040C70(CPU *c) { FN_ENTER(0x80040C70); ovr_CdIntToPos(c); }
void ovr_CdPosToInt(CPU *c);
void f_80040D74(CPU *c) { FN_ENTER(0x80040D74); ovr_CdPosToInt(c); }
void ovr_CdSearchFile(CPU *c);
void f_800424DC(CPU *c) { FN_ENTER(0x800424DC); ovr_CdSearchFile(c); }
void ovr_CdRead(CPU *c);
void f_800432CC(CPU *c) { FN_ENTER(0x800432CC); ovr_CdRead(c); }
void ovr_CdReadSync(CPU *c);
void f_800433AC(CPU *c) { FN_ENTER(0x800433AC); ovr_CdReadSync(c); }
void ovr__card_info(CPU *c);
void f_800444AC(CPU *c) { FN_ENTER(0x800444AC); ovr__card_info(c); }
void ovr__card_load(CPU *c);
void f_800444BC(CPU *c) { FN_ENTER(0x800444BC); ovr__card_load(c); }
void ovr__card_clear(CPU *c);
void f_800444CC(CPU *c) { FN_ENTER(0x800444CC); ovr__card_clear(c); }
void ovr_InitCARD(CPU *c);
void f_80044524(CPU *c) { FN_ENTER(0x80044524); ovr_InitCARD(c); }
void ovr_StartCARD(CPU *c);
void f_80044578(CPU *c) { FN_ENTER(0x80044578); ovr_StartCARD(c); }
void ovr_StopCARD(CPU *c);
void f_800445B0(CPU *c) { FN_ENTER(0x800445B0); ovr_StopCARD(c); }
void ovr_PCclose(CPU *c);
void f_80044830(CPU *c) { FN_ENTER(0x80044830); ovr_PCclose(c); }
void ovr_PCcreat(CPU *c);
void f_80044840(CPU *c) { FN_ENTER(0x80044840); ovr_PCcreat(c); }
void ovr_PCwrite(CPU *c);
void f_80044860(CPU *c) { FN_ENTER(0x80044860); ovr_PCwrite(c); }
void ovr_Program_End(CPU *c);
void f_80044938(CPU *c) { FN_ENTER(0x80044938); ovr_Program_End(c); }
void ovr_strcat(CPU *c);
void f_80044978(CPU *c) { FN_ENTER(0x80044978); ovr_strcat(c); }
void ovr_strcpy(CPU *c);
void f_800449A8(CPU *c) { FN_ENTER(0x800449A8); ovr_strcpy(c); }
void ovr_strlen(CPU *c);
void f_800449B8(CPU *c) { FN_ENTER(0x800449B8); ovr_strlen(c); }
void ovr_bzero(CPU *c);
void f_800449C8(CPU *c) { FN_ENTER(0x800449C8); ovr_bzero(c); }
void ovr_memcpy(CPU *c);
void f_800449D8(CPU *c) { FN_ENTER(0x800449D8); ovr_memcpy(c); }
void ovr_memset(CPU *c);
void f_800449E8(CPU *c) { FN_ENTER(0x800449E8); ovr_memset(c); }
void ovr_rand(CPU *c);
void f_800449F8(CPU *c) { FN_ENTER(0x800449F8); ovr_rand(c); }
void ovr_srand(CPU *c);
void f_80044A08(CPU *c) { FN_ENTER(0x80044A08); ovr_srand(c); }
void ovr_sprintf(CPU *c);
void f_80044A28(CPU *c) { FN_ENTER(0x80044A28); ovr_sprintf(c); }
void ovr_Memory_Compare(CPU *c);
void f_80045300(CPU *c) { FN_ENTER(0x80045300); ovr_Memory_Compare(c); }
