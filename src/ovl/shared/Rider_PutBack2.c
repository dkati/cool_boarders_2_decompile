/* for: bp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s32 v[10];
} S80073B2C_H; /* 0x28, every 0x58 from +0x28 */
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
void Rider_PutBack2(void *p, s32 pad, s32 k) {
    u8 snd = *((u8 *)p + RIDER_SOUND);
    s8 quiet = *((u8 *)p + RIDER_WHO);
    u8 *e;
    s32 t;
    s32 i;

    if (k >= 0 && *(s16 *)(e = (u8 *)g_RespawnSpots + k * 12) >= 0) {
        Camera_SetView(p, pad);
        H(RIDER_ROLL) = 0;
        H(RIDER_PITCH) = 0;
        World_SetTurn((SVECTOR *)((u8 *)p + 0x1D8));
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
    W(RIDER_OUTSIDE) = 0;
    if (quiet <= 0) {
        *((u8 *)p + RIDER_DARK) = 0;
    }
    SnowSpray_Add(*(void **)((u8 *)p + RIDER_SPRAY), 0, 0, 0, 1);
    t = W(RIDER_TIME);
    if (t < 7500) {
        W(RIDER_TIME) = t + 1;
        H(RIDER_RECORD_KEYS + t * 2) = W(RIDER_KEYS);
    }
    for (i = 2; i != 0; i--) {
        *(S80073B2C_H *)((u8 *)p + 0x28 + i * 0x58) = *(S80073B2C_H *)((u8 *)p + 0x28 + (i - 1) * 0x58);
    }
}
#undef H
#undef W
#undef START_SOUND
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutBack2);
#endif
