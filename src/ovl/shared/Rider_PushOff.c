/* for: sbc2 tm */
extern s16 g_StartLightLane2;   /* palette order, 1 or 2 */
extern void SoundQueue_AddEffect();
extern void StartLights_ShowGo(s16 mode);
extern void StartLights_ShowReady(s16 mode);
extern void Speaker_Say();  /* start a tune */
extern void Rider_SetPose2(u8 *r, s32 pose, s32 a2, s32 from);

#ifdef NON_MATCHING
/* One frame of the pose before a run; t counts down (-1 starts at 0x82, -2 at
   0x46). Poses 0x60, 0x61, 0x62 and the stance; player 1 gets the sounds.
   With hold, t stops at 0x47. Returns the new t. */
s32 Rider_PushOff(u8 *r, s32 t, s32 hold) {
    s8 who = r[RIDER_WHO];

    if (t == -1) {
        t = 0x82;
    } else if (t == -2) {
        t = 0x46;
    }
    if (t >= 0x47) {
        Rider_SetPose2(r, 0x60, 1, 0);
        if (hold && t < 0x48) {
            return t;
        }
    } else if (t >= 0x29) {
        if (t == 0x46) {
            *(s32 *)(r + RIDER_START_SIGN) = 0;
            if (who <= 0) {
                SoundQueue_AddEffect(0x10, 0x80);
#ifdef OVL_TM
                Speaker_Say(1);
#else
                Speaker_Say(0);
                g_StartLightLane2 = (*(u16 *)(*(u8 **)(r + RIDER_START) + 0x58) & 1) ? 1 : 2;
                StartLights_ShowReady(g_StartLightLane2);
#endif
            }
        }
        Rider_SetPose2(r, 0x61, 1, 0);
    } else if (t < 0x1F) {
        if (t == 0x1E) {
            StartLights_ShowGo(g_StartLightLane2);
            World_SetTurn((SVECTOR *)(r + RIDER_ROLL));
            Rider_Push2(r, 0);
            if (who <= 0) {
                SoundQueue_AddEffect(0x19, 0x80);
#ifdef OVL_TM
                Speaker_Say(2);
#else
                Speaker_Say(1);
#endif
            }
        }
        Rider_SetPose2(r, t < 0xB ? *(s16 *)(r + RIDER_SWITCH) + 0x24 : 0x62, 1, -1);
    }
    return t - 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PushOff);
#endif
