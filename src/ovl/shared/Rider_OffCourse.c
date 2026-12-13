/* for: comb free hp vs */
#ifdef OVL_HP
#define RI_SPEED Rider_AddGravity2
#define RI_GRIND Rider_Grind2
#define RI_LIMIT Rider_LimitSpeed2
#define RI_CLEAR Rider_ClearState2
#define RI_FOLLOW Camera_FollowFar2
#else
#define RI_SPEED Rider_AddGravity
#define RI_GRIND Rider_Grind
#define RI_LIMIT Rider_LimitSpeed
#define RI_CLEAR Rider_ClearState
#define RI_FOLLOW Camera_FollowFar
#endif
extern u16 g_ButtonJump;
extern long SquareRoot12();
extern long catan();
extern void RI_SPEED();
extern void RI_LIMIT();
extern void RI_GRIND();
extern void RI_CLEAR();
extern void RI_FOLLOW();
extern void Rider_PutBack();
extern void Figure_Play();
extern void Camera_SetView();
extern s32 Rider_PutOnGround();
extern void SnowSpray_Add();
extern void SnowSpray_Clear();
extern void Camera_SetOffset();
extern void Camera_SetOffsetCopy();
extern void Camera_LookAt();

#ifdef NON_MATCHING
/* One frame of a rider that fell: keep moving and turning, run the
   camera, count RIDER_OUT_LEFT down (fading out over the last 30 frames), and at
   0 put the rider back at the respawn spot for its triangle */
void Rider_OffCourse(u8 *r, s32 pad) {
    s32 vx = *(s32 *)(r + RIDER_VELOCITY) >> 6;
    s32 vz = *(s32 *)(r + RIDER_VELOCITY + 8) >> 6;
    s8 hold = r[RIDER_WHO];
    u8 *cam = *(u8 **)(r + RIDER_CAMERA);
    s32 keys = *(s32 *)(r + RIDER_KEYS) ^ *(s32 *)(r + RIDER_LAST);
    s32 *pos = (s32 *)(r + RIDER_POS);
    s32 *prev = (s32 *)(r + RIDER_LAST_POS);
    s32 t, v, i, n, flag, ang;
    s16 *e;
    s16 *spots = (s16 *)g_RespawnSpots; /* respawn spots: key, tri, slot, angle, x, z */
    u8 *rec;

    *(s32 *)(r + RIDER_VELOCITY + 0x10) = SquareRoot12(vx * vx + vz * vz);
    RI_SPEED(r);
    RI_LIMIT(r, *(s16 *)(r + RIDER_LAST_AIR), -1, keys & (g_ButtonJump << (pad * 16)), 0, 0);
    RI_GRIND(r);
    v = *(s16 *)(r + RIDER_SWITCH) + 7;
    *(s32 *)(r + RIDER_POSE) = v;
    Figure_Play(r + RIDER_FIGURE, v, 2, 0);
    switch (*(s16 *)(cam + 2)) {
    case 1:
        Camera_SetOffsetCopy(r, r + RIDER_GONE_POS);
        break;
    case 5:
        Camera_LookAt(r, r + RIDER_GONE_POS);
        break;
    default:
        Camera_SetOffset(r, r + RIDER_GONE_POS);
        break;
    }
    if (*(s32 **)(cam + 0x28) != NULL) { /* empty in view 5; the PS1 wrote to address 0 */
        **(s32 **)(cam + 0x28) = 0;
    }
    t = --*(s32 *)(r + RIDER_OUT_LEFT);
    if (t < 30 && hold <= 0 && (s8)r[RIDER_WHO] <= 0) {
        v = ((40 - t) << 8) / 40;
        r[RIDER_DARK] = v < 0x100 ? v : 0xFF;
    }
    if (*(s32 *)(r + RIDER_OUT_LEFT) == 0) {
        RI_CLEAR(r, *(s16 *)(r + RIDER_SWITCH));
        Camera_SetView(r, 4);
        for (i = 0; spots[i * 6] >= 0; i++) {
            if (*(s32 *)(r + RIDER_GONE_PIECE) == spots[i * 6]) {
                break;
            }
        }
        e = spots + i * 6;
        if (e[0] >= 0) {
            n = e[1];
            if (n < 0) {
                n = (s16)*(s32 *)(r + RIDER_GONE_PIECE);
            }
            Rider_PutOnGround(r, n, e[4], 0, e[5]);
            ang = e[3];
            if (*(s16 *)(r + RIDER_SWITCH) != 0) {
                ang += 0x800;
            }
            *(s16 *)(r + RIDER_YAW) = ang;
            *(s16 *)(r + RIDER_SNOW) = (s8)e[2];
        } else {
            Rider_PutOnGround(r, *(s32 *)(r + RIDER_GONE_PIECE), 0, 0, 0);
        }
        *(s32 *)(r + RIDER_FRAME) = -1;
        *(s32 *)(r + RIDER_POSE) = *(s16 *)(r + RIDER_SWITCH) + 0x24;
        ang = *(s16 *)(r + RIDER_YAW);
        v = (catan(0x800) * 3600) >> 12;
        if (*(s16 *)(r + RIDER_SWITCH) != 0) {
            ang += 0x800;
        }
        Camera_Clear((void *)cam, v, ang, pos[0], pos[1], pos[2]);
        for (n = 0; n < 4; n++) {
            RI_FOLLOW(r, 0, 0);
        }
        *(s16 *)(r + RIDER_LAST_AIR) = 0;
        if (*(s32 *)(r + RIDER_TRICK_LIST + 0x3C) != 0) {
            s16 k = *(s16 *)(r + RIDER_TRICK_LIST + 0x3A);
            *(s32 *)(r + RIDER_TRICK_LIST + 0x3C) = 0;
            rec = *(u8 **)(r + RIDER_TRICK_LIST);
            if (k < *(s16 *)(r + RIDER_TRICK_LIST + 0x38) && rec != NULL) {
                *(s32 *)(rec + k * TRICK_SIZE + 0x28) = *(s32 *)(r + RIDER_TRICK_LIST + 0x2C);
                *(s32 *)(rec + *(s16 *)(r + RIDER_TRICK_LIST + 0x3A) * TRICK_SIZE + 0x2C) = *(s32 *)(r + RIDER_TRICK_LIST + 0x30);
                (*(s16 *)(r + RIDER_TRICK_LIST + 0x3A))++;
            }
        }
        Rider_PutBack(r, pad, i);
        SnowSpray_Clear(*(void **)(r + RIDER_SPRAY));
    }
#if !defined(OVL_HP) && !defined(OVL_VS)
    if (*(s16 *)(r + RIDER_AIR) == 0 || *(s16 *)(r + RIDER_AIR) < 0) {
        flag = 1;
    } else {
        flag = *(s16 *)(r + RIDER_AIR) >= 3;
    }
    SnowSpray_Add(*(void **)(r + RIDER_SPRAY), pos[0] - prev[0], pos[1] - prev[1], pos[2] - prev[2], flag);
#endif
    n = *(s32 *)(r + RIDER_TIME);
    if (n < 7500) {
        *(s32 *)(r + RIDER_TIME) = n + 1;
        *(s16 *)(r + RIDER_RECORD_KEYS + n * 2) = *(s32 *)(r + RIDER_KEYS);
    }
    for (i = 0; i < 2; i++) {
        s32 *d = (s32 *)(r + RIDER_LAST2 - i * 0x58);
        s32 *s = (s32 *)(r + RIDER_LAST - i * 0x58);
        for (n = 0; n < 10; n++) {
            d[n] = s[n];
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_OffCourse);
#endif
#undef RI_SPEED
#undef RI_GRIND
#undef RI_LIMIT
#undef RI_CLEAR
#undef RI_FOLLOW
