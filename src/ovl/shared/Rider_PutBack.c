/* for: comb free hp vs */
#ifdef OVL_HP
#define BACK_TURN Rider_PushCopy2
#define BACK_HERE Rider_WaitToPush2
#else
#define BACK_TURN Rider_PushCopy
#define BACK_HERE Rider_WaitToPush
#endif
#ifdef OVL_COMB
#define BACK_VOICE 0x10
#elif defined(OVL_FREE)
#define BACK_VOICE 0xF
#else
#define BACK_VOICE -1
#endif
extern void Camera_SetView();
extern void BACK_TURN();
extern void Speaker_Say();
extern void BACK_HERE();
extern void SnowSpray_Add();

#ifdef NON_MATCHING
/* Put the rider back on the course: at respawn spot i, or (i < 0 or no such
   spot) where he is */
void Rider_PutBack(u8 *r, s32 pad, s32 i) {
    s8 num = *(s8 *)(r + RIDER_WHO);
    u8 voice = r[RIDER_SOUND];
    s32 t;

    if (i >= 0 && g_RespawnSpots->p[i].unk0 >= 0) {
        Camera_SetView(r, 0);
        *(s16 *)(r + RIDER_ROLL) = 0;
        *(s16 *)(r + RIDER_PITCH) = 0;
        s_comb_800966A8((SVECTOR *)(r + RIDER_ROLL));
        if (((s8 *)&g_RespawnSpots->p[i])[5] != 0) {
            BACK_TURN(r, 0);
            BACK_TURN(r, 0);
            BACK_TURN(r, 0);
            BACK_TURN(r, 0);
        }
        if (num == 0 && voice != 0) {
            Speaker_Say(BACK_VOICE);
        }
    } else {
        BACK_HERE(r, pad);
    }
    *(s32 *)(r + RIDER_OUTSIDE) = 0;
    if (num <= 0) {
        r[RIDER_DARK] = 0;
    }
#if !defined(OVL_HP) && !defined(OVL_VS)
    SnowSpray_Add(*(void **)(r + RIDER_SPRAY), 0, 0, 0, 1);
#endif
    t = *(s32 *)(r + RIDER_TIME);
    if (t < 7500) {
        *(s32 *)(r + RIDER_TIME) = t + 1;
        *(s16 *)(r + RIDER_RECORD_KEYS + t * 2) = *(s32 *)(r + RIDER_KEYS);
    }
    /* the last two positions */
    memcpy(r + RIDER_LAST2, r + RIDER_LAST, 0x58);
    memcpy(r + RIDER_LAST, r + RIDER_KEYS, 0x58);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutBack);
#endif
#undef BACK_TURN
#undef BACK_HERE
#undef BACK_VOICE
