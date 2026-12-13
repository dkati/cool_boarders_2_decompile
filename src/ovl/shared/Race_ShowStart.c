/* for: bp comb free hp omt sbc1 vs */
#if defined(OVL_COMB) || defined(OVL_VS)
#define START_LIGHT g_StartLightLane
#else
#define START_LIGHT g_StartLightLane2
#endif
#if defined(OVL_COMB) || defined(OVL_HP)
#define START_VOICE 2          /* tune of the push, the next one follows */
#elif defined(OVL_FREE) || defined(OVL_BP)
#define START_VOICE 1
#elif defined(OVL_VS)
#define START_VOICE 0
#endif
#define START_POSE BY_RIDER(Rider_SetPose, Rider_SetPose2, Rider_SetPose, Rider_SetPose)
#define START_TURN BY_RIDER(Rider_Push, Rider_Push2, Rider_Push2, Rider_Push2)
#define START_SPRAY BY_RIDER(Rider_UpdateBoardSound, Rider_UpdateBoardSound2, Rider_UpdateBoardSound2, Rider_UpdateBoardSound2)
extern u16 g_ButtonR1;   /* R1 of pad 2 switches g_StartR1Switch, which nothing uses */
extern u16 g_ButtonStart;   /* start */
extern s16 START_LIGHT;
extern s32 g_StartR1Switch;
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern void SoundQueue_AddEffect();
extern void Speaker_Say();  /* start a tune */
extern void START_POSE(u8 *r, s32 pose, s32 a2, s32 from);
extern void StartLights_ShowGo(s16 mode);
extern void World_SetTurn(SVECTOR *r);

#ifdef NON_MATCHING
/* The start of a run for one or two riders. mode 4 shows all of it: they wait
   up to 60 frames (Start skips this; not in COMB and VS), then push off; any
   other mode goes straight to the last 30 frames, in which the run begins. */
void Race_ShowStart(u8 *r, u8 *r2, s32 mode) {
    u32 pad = 0, last;
    s32 i, k, pose;
    s32 vx, vz;
    u8 *rr[2];

    rr[0] = r;
    rr[1] = r2;
    SnowSpray_Clear(*(void **)(r + RIDER_SPRAY));
    if (r2 != 0) {
        SnowSpray_Clear(*(void **)(r2 + RIDER_SPRAY));
    }
    if (mode == 4) {
#if !defined(OVL_COMB) && !defined(OVL_VS)
        u32 pad2 = 0, last2;

        for (i = 0; i < 60; i++) {
            last = pad;
            Race_StartFrame();
            last2 = pad2;
            pad = RacePads_Read();
            pad2 = RacePads_Swap(pad);
            *(u32 *)(r + RIDER_KEYS) = pad;
            if (((pad ^ last) & pad & g_ButtonStart) || ((pad2 ^ last2) & pad2 & g_ButtonStart)) {
                break;
            }
            if ((pad ^ last) & pad & (g_ButtonR1 << 16)) {
                g_StartR1Switch = ~g_StartR1Switch;
            }
            for (k = 0; k < 2; k++) {
                if (rr[k] != 0) {
                    START_POSE(rr[k], 0x60, 1, 0);
                }
            }
            Race_DrawFrame(mode, mode, 0);
        }
#endif
        SoundQueue_AddEffect(0x10, 0x80);
#ifdef START_VOICE
        Speaker_Say(START_VOICE);
        *(s32 *)(r + RIDER_START_SIGN) = 0;
#endif
        for (i = 0; i < 30; i++) {
            last = pad;
            Race_StartFrame();
            pad = RacePads_Read();
            RacePads_Swap(pad);
            *(u32 *)(r + RIDER_KEYS) = pad;
            if ((pad ^ last) & pad & (g_ButtonR1 << 16)) {
                g_StartR1Switch = ~g_StartR1Switch;
            }
            for (k = 0; k < 2; k++) {
                if (rr[k] != 0) {
                    pose = *(s32 *)(rr[k] + RIDER_START_SWITCH) != 0 && g_Race->mode == 3 ? 0x63 : 0x61;
                    START_POSE(rr[k], pose, 1, 0);
                }
            }
            Race_DrawFrame(mode, mode, 0);
        }
        for (i = 0; i < 8; i++) {
            Race_StartFrame();
            Race_DrawFrame(mode, mode, 0);
        }
        SoundQueue_AddEffect(0x19, 0x80);
#ifdef START_VOICE
        Speaker_Say(START_VOICE + 1);
#endif
    }
    StartLights_ShowGo(START_LIGHT);
    World_SetTurn((SVECTOR *)(r + RIDER_ROLL));
    START_TURN(r, 0);
    if (r2 != 0) {
        START_TURN(r2, 0);
    }
    for (i = 0; i < 30; i++) {
        last = pad;
        Race_StartFrame();
        pad = RacePads_Read();
        RacePads_Swap(pad);
        *(u32 *)(r + RIDER_KEYS) = pad;
        if ((pad ^ last) & pad & (g_ButtonR1 << 16)) {
            g_StartR1Switch = ~g_StartR1Switch;
        }
        for (k = 0; k < 2; k++) {
            if (rr[k] != 0) {
                if (i < 20) {
                    pose = *(s32 *)(rr[k] + RIDER_START_SWITCH) != 0 && g_Race->mode == 3 ? 0x64 : 0x62;
                } else {
                    pose = *(s16 *)(rr[k] + RIDER_SWITCH) + 0x24;
                }
                START_POSE(rr[k], pose, 1, -1);
            }
        }
        vx = (*(s32 *)(r + RIDER_VELOCITY) >> 4) / 30 >> 6;
        vz = (*(s32 *)(r + RIDER_VELOCITY + 0x8) >> 4) / 30 >> 6;
        START_SPRAY((void *)r, SquareRoot12(vx * vx + vz * vz) >> 12);
        Race_DrawFrame(mode, mode, 0);
    }
    RacePads_Clear();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_ShowStart);
#endif
#undef START_LIGHT
#undef START_VOICE
#undef START_POSE
#undef START_TURN
#undef START_SPRAY
