/* Functions the race start and the race loops call */
extern void Race_ClearFlags(void);
extern void Lights_Set(s32 set);
extern void Race_ClearSpare(s32 demo);
extern void Shadow_Init(s32 on);
extern void TextMenu_Reset(void);
extern void RespawnSpots_Select(s32 i);
extern void RacePads_Clear(void);
extern void Hud_SetFonts(void);
extern s32 Hud_AllocDigits(void);
extern void Hud_FreeDigits(void);
extern void Snowfall_Create(s32 n);
extern void Snowfall_Free(void);
extern void Waterfall_SetUp(s16 mirror);
extern void StartLights_Save(void);
extern void StartLights_ShowReady(s16 mode);
extern void Flyer_SetUp(u8 *tmd, s32 course, s32 loaded, s32 mirror);
extern void NearModel_SetClip(s32 a0, s32 a1);
extern void Anim_SetLights(LightWords *a, LightWords *b, LightWords *c);
