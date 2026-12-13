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
void Rider_PutBack(Rider *r, s32 pad, s32 i) {
    s8 num = r->who;
    u8 voice = r->sound;
    s32 t;

    if (i >= 0 && g_RespawnSpots->p[i].piece >= 0) {
        Camera_SetView(r, 0);
        r->turn.vx = 0;
        r->turn.vz = 0;
        World_SetTurn(&r->turn);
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
    r->outside = 0;
    if (num <= 0) {
        r->dark = 0;
    }
#if !defined(OVL_HP) && !defined(OVL_VS)
    SnowSpray_Add(r->spray, 0, 0, 0, 1);
#endif
    t = r->time;
    if (t < 7500) {
        r->time = t + 1;
        *(s16 *)&r->record.keys[t] = r->now.keys;
    }
    /* the last two positions */
    memcpy(&r->last2, &r->last, 0x58);
    memcpy(&r->last, &r->now, 0x58);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutBack);
#endif
#undef BACK_TURN
#undef BACK_HERE
#undef BACK_VOICE
