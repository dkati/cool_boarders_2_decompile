/* for: bp omt sbc1 sbc2 tm */
typedef struct {
    s32 v[10];
} RiderStepCopy; /* 0x28, every 0x58 from +0x28 */
extern void Camera_SetView();
extern void Rider_PushCopy2();
extern void Rider_WaitToPush2();
extern void SnowSpray_Add();
extern void Speaker_Say();

#ifdef OVL_BP
#define START_SOUND 0xF
#else
#define START_SOUND BY_RIDER(0, -1, 6, 0)
#endif

#ifdef NON_MATCHING
/* One frame of the rider in the start gate (k: the gate entry, -1 none) */
void Rider_PutBack2(Rider *p, s32 pad, s32 k) {
    u8 snd = p->sound;
    s8 quiet = p->who;
    u8 *e;
    s32 t;
    s32 i;

    if (k >= 0 && *(s16 *)(e = (u8 *)g_RespawnSpots + k * 12) >= 0) {
        Camera_SetView(p, pad);
        p->turn.vx = 0;
        p->turn.vz = 0;
        World_SetTurn(&p->turn);
        if (((s8 *)((u8 *)g_RespawnSpots + k * 12))[5] != 0) {
            Rider_PushCopy2(p, 0);
            Rider_PushCopy2(p, 0);
            Rider_PushCopy2(p, 0);
            Rider_PushCopy2(p, 0);
        }
        if (quiet == 0 && snd != 0) {
            Speaker_Say(START_SOUND);
        }
    } else {
        Rider_WaitToPush2(p, pad);
    }
    p->outside = 0;
    if (quiet <= 0) {
        p->dark = 0;
    }
    SnowSpray_Add(p->spray, 0, 0, 0, 1);
    t = p->time;
    if (t < 7500) {
        p->time = t + 1;
        *(s16 *)&p->record.keys[t] = p->now.keys;
    }
    for (i = 2; i != 0; i--) {
        *(RiderStepCopy *)(&p->now + i) = *(RiderStepCopy *)(&p->now + (i - 1));
    }
}
#undef START_SOUND
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutBack2);
#endif
