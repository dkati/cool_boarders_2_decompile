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
s32 Rider_RideOut(Rider *r, s32 t) {
    s32 *pos = r->now.pos;
    s32 *old = r->last.pos;
    s32 stood = r->last.air;
    s32 keys = g_Buttons[2] | g_Buttons[6];
    s32 pose = r->switched + 0x24;
    s32 i, n;

    r->now.keys = keys;
    if (t < 0x1E) {
        if (t == 0) {
            t = 1;
            r->velocity[0] /= 2;
            r->velocity[2] /= 2;
        }
        Rider_Move(r, 0, 0);
        if (stood == 0) {
            t++;
        }
    } else {
        Figure_Play(&r->figure, pose, 2, 0);
        r->figure.pose = pose;
    }
#ifndef OVL_VS
    n = r->now.air;
    SnowSpray_Add(r->spray, pos[0] - old[0], pos[1] - old[1], pos[2] - old[2], n <= 0 || n >= 3);
#endif
    n = r->time;
    ++r->frames;
    if (n < 0x1D4C) {
        r->time = n + 1;
        *(s16 *)&r->record.keys[n] = keys;
    }
    for (i = 1; i >= 0; i--) {
        (&r->last)[i] = (&r->now)[i];
    }
    return t;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_RideOut);
#endif
