/* for: comb vs */
typedef struct {
    s32 w[0x16];
} S8006963C;   /* one kept state, 0x58 bytes */
extern s32 Rider_Move();
extern void Figure_Play();
extern void SnowSpray_Add();

#ifdef NON_MATCHING
/* One frame of a rider past the finish: ride on until standing (t counts the
   frames without speed), from t = 0x1E stand in the stance pose. Keeps the
   pads for the replay and the last positions. Returns the new t. */
s32 Rider_RideOut(u8 *r, s32 t) {
    s32 *pos = (s32 *)(r + RIDER_POS);
    s32 *old = (s32 *)(r + RIDER_LAST_POS);
    s32 stood = *(s16 *)(r + RIDER_LAST_AIR);
    s32 keys = g_Buttons[2] | g_Buttons[6];
    s32 pose = *(s16 *)(r + RIDER_SWITCH) + 0x24;
    s32 i, n;

    *(s32 *)(r + RIDER_KEYS) = keys;
    if (t < 0x1E) {
        if (t == 0) {
            t = 1;
            *(s32 *)(r + RIDER_VELOCITY) /= 2;
            *(s32 *)(r + RIDER_VELOCITY + 0x8) /= 2;
        }
        Rider_Move(r, 0, 0);
        if (stood == 0) {
            t++;
        }
    } else {
        Figure_Play(r + RIDER_FIGURE, pose, 2, 0);
        *(s32 *)(r + RIDER_POSE) = pose;
    }
#ifndef OVL_VS
    n = *(s16 *)(r + RIDER_AIR);
    SnowSpray_Add(*(void **)(r + RIDER_SPRAY), pos[0] - old[0], pos[1] - old[1], pos[2] - old[2], n <= 0 || n >= 3);
#endif
    n = *(s32 *)(r + RIDER_TIME);
    ++*(s32 *)(r + RIDER_FRAMES);
    if (n < 0x1D4C) {
        *(s32 *)(r + RIDER_TIME) = n + 1;
        *(s16 *)(r + RIDER_RECORD_KEYS + n * 2) = keys;
    }
    for (i = 1; i >= 0; i--) {
        *(S8006963C *)(r + RIDER_LAST + i * 0x58) = *(S8006963C *)(r + RIDER_KEYS + i * 0x58);
    }
    return t;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_RideOut);
#endif
