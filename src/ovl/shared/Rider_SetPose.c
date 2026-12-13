/* for: comb free hp vs */
#ifdef OVL_HP
#define RI_SPEED Rider_AddGravity2
#define RI_GRIND Rider_Grind2
#else
#define RI_SPEED Rider_AddGravity
#define RI_GRIND Rider_Grind
#endif
extern s32 Ground_Height();
extern s32 Rider_FindGround();
extern void Camera_AddPoint();
extern void Figure_Play();
extern void SnowSpray_Add();
extern void RI_SPEED();
extern void RI_GRIND();
extern long SquareRoot12();

#ifdef NON_MATCHING
/* Put the rider on the course (model pose `pose`, a2; if from == -1 keep
   the speed and recompute it, else find the ground under 0x2C), reset the
   body and board matrices, the list and the last two motion states */
void Rider_SetPose(Rider *r, s32 pose, s32 a2, s32 from) {
    u8 *cam = (u8 *)r->camera;
    u8 q[0x58];
    s32 *pos = r->now.pos;
    s32 *prev = r->last.pos;
    s32 y, y2, vx, vz, keep, flag, i;

    r->push[0] = 0;
    r->push[1] = 0;
    r->push[2] = 0;
    *(s32 *)(q + 0x4) = 0;
    *(s32 *)(q + 0x8) = 0x800;
    *(s32 *)(q + 0xC) = 0;
    *(s16 *)(q + 0x14) = -1;
    *(s16 *)(q + 0x16) = 2;
    *(s32 *)(q + 0x4C) = 0;
    *(s32 *)(q + 0x18) = 0;
    *(s32 *)(q + 0x54) = 0;
    *(s32 *)(q + 0x50) = 0;
    World_SetTurn(&r->turn);
    Rider_FindGround(r);
    if (from == -1) {
        vx = ((r->velocity[0] >> 4) / 30) >> 6;
        vz = ((r->velocity[2] >> 4) / 30) >> 6;
        r->speed = SquareRoot12(vx * vx + vz * vz);
        RI_SPEED(r);
        RI_GRIND(r);
    } else {
        y = Ground_Height(pos, r->now.piece, q, 0);
        *(s32 *)(q + 0x4) = 0;
        *(s32 *)(q + 0xC) = 0;
        *(s16 *)(q + 0x14) = -1;
        *(s16 *)(q + 0x16) = 2;
        *(s32 *)(q + 0x4C) = 0;
        *(s32 *)(q + 0x18) = 0;
        *(s32 *)(q + 0x54) = 0;
        *(s32 *)(q + 0x50) = 0;
        y2 = Ground_Height(pos, r->now.piece, q, 1);
        if (*(s16 *)(q + 0x14) >= 0 && y2 < y && y2 >= r->now.pos[1]) {
            y = y2;
        }
        pos[1] = y;
    }
    Camera_AddPoint(cam, pos);
    Figure_Play(&r->figure, pose, a2, 0);
    keep = r->boardCoord.coord.t[1];
    r->figure.pose = pose;
    r->coord.coord = g_IdentityMatrix;
    r->boardCoord.coord = g_IdentityMatrix;
    RotMatrixY(r->turn.vy, &r->coord.coord);
    RotMatrixX(r->tilt, &r->boardCoord.coord);
    r->boardCoord.coord.t[1] = keep;
    r->coord.flag = 0;
    r->boardCoord.flag = 0;
#if !defined(OVL_HP) && !defined(OVL_VS)
    if (r->now.air == 0 || r->now.air < 0) {
        flag = 1;
    } else {
        flag = r->now.air >= 3;
    }
    SnowSpray_Add(r->spray, pos[0] - prev[0], pos[1] - prev[1], pos[2] - prev[2], flag);
#endif
    for (i = 0; i < 2; i++) {
        /* motion states at 0x28 + n * 0x58: n = 1 -> 2, then 0 -> 1 */
        u8 *d = (u8 *)(&r->last2 - i);
        u8 *s = (u8 *)(&r->last - i);
        s32 k;
        for (k = 0; k < 0x28; k += 4) {
            *(s32 *)(d + k) = *(s32 *)(s + k);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SetPose);
#endif
#undef RI_SPEED
#undef RI_GRIND
