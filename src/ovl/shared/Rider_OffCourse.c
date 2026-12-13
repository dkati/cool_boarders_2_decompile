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
void Rider_OffCourse(Rider *r, s32 pad) {
    s32 vx = r->velocity[0] >> 6;
    s32 vz = r->velocity[2] >> 6;
    s8 hold = (u8)r->who;
    u8 *cam = (u8 *)r->camera;
    s32 keys = r->now.keys ^ r->last.keys;
    s32 *pos = r->now.pos;
    s32 *prev = r->last.pos;
    s32 t, v, i, n, flag, ang;
    s16 *e;
    s16 *spots = (s16 *)g_RespawnSpots; /* respawn spots: key, tri, slot, angle, x, z */
    u8 *rec;

    r->speed = SquareRoot12(vx * vx + vz * vz);
    RI_SPEED(r);
    RI_LIMIT(r, r->last.air, -1, keys & (g_Buttons[5] << (pad * 16)), 0, 0);
    RI_GRIND(r);
    v = r->switched + 7;
    r->figure.pose = v;
    Figure_Play(&r->figure, v, 2, 0);
    switch (*(s16 *)(cam + 2)) {
    case 1:
        Camera_SetOffsetCopy(r, r->gonePos);
        break;
    case 5:
        Camera_LookAt(r, r->gonePos);
        break;
    default:
        Camera_SetOffset(r, r->gonePos);
        break;
    }
    if (*(s32 **)(cam + 0x28) != NULL) { /* empty in view 5; the PS1 wrote to address 0 */
        **(s32 **)(cam + 0x28) = 0;
    }
    t = --r->outLeft;
    if (t < 30 && hold <= 0 && (s8)(u8)r->who <= 0) {
        v = ((40 - t) << 8) / 40;
        r->dark = v < 0x100 ? v : 0xFF;
    }
    if (r->outLeft == 0) {
        RI_CLEAR(r, r->switched);
        Camera_SetView(r, 4);
        for (i = 0; spots[i * 6] >= 0; i++) {
            if (r->gonePiece == spots[i * 6]) {
                break;
            }
        }
        e = spots + i * 6;
        if (e[0] >= 0) {
            n = e[1];
            if (n < 0) {
                n = (s16)r->gonePiece;
            }
            Rider_PutOnGround(r, n, e[4], 0, e[5]);
            ang = e[3];
            if (r->switched != 0) {
                ang += 0x800;
            }
            r->turn.vy = ang;
            r->snow = (s8)e[2];
        } else {
            Rider_PutOnGround(r, r->gonePiece, 0, 0, 0);
        }
        r->figure.frame = -1;
        r->figure.pose = r->switched + 0x24;
        ang = r->turn.vy;
        v = (catan(0x800) * 3600) >> 12;
        if (r->switched != 0) {
            ang += 0x800;
        }
        Camera_Clear((void *)cam, v, ang, pos[0], pos[1], pos[2]);
        for (n = 0; n < 4; n++) {
            RI_FOLLOW(r, 0, 0);
        }
        r->last.air = 0;
        if (r->inJump != 0) {
            s16 k = r->trickCount;
            r->inJump = 0;
            rec = (u8 *)r->tricks;
            if (k < r->trickMax && rec != NULL) {
                *(s32 *)(rec + k * TRICK_SIZE + 0x28) = r->jump.fromX;
                *(s32 *)(rec + r->trickCount * TRICK_SIZE + 0x2C) = r->jump.fromZ;
                r->trickCount++;
            }
        }
        Rider_PutBack(r, pad, i);
        SnowSpray_Clear(r->spray);
    }
#if !defined(OVL_HP) && !defined(OVL_VS)
    if (r->now.air == 0 || r->now.air < 0) {
        flag = 1;
    } else {
        flag = r->now.air >= 3;
    }
    SnowSpray_Add(r->spray, pos[0] - prev[0], pos[1] - prev[1], pos[2] - prev[2], flag);
#endif
    n = r->time;
    if (n < 7500) {
        r->time = n + 1;
        *(s16 *)&r->record.keys[n] = r->now.keys;
    }
    for (i = 0; i < 2; i++) {
        s32 *d = (s32 *)(&r->last2 - i);
        s32 *s = (s32 *)(&r->last - i);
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
