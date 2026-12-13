/* for: comb free hp vs */
#ifdef OVL_HP
#define RI_SPEED Rider_AddGravity2
#define RI_GRIND Rider_Grind2
#else
#define RI_SPEED Rider_AddGravity
#define RI_GRIND Rider_Grind
#endif
#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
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
void Rider_SetPose(u8 *r, s32 pose, s32 a2, s32 from) {
    u8 *cam = *(u8 **)(r + RIDER_CAMERA);
    u8 q[0x58];
    s32 *pos = (s32 *)(r + RIDER_POS);
    s32 *prev = (s32 *)(r + RIDER_LAST_POS);
    s32 y, y2, vx, vz, keep, flag, i;

    W(RIDER_PUSH) = 0;
    W(RIDER_PUSH + 4) = 0;
    W(RIDER_PUSH + 8) = 0;
    *(s32 *)(q + 0x4) = 0;
    *(s32 *)(q + 0x8) = 0x800;
    *(s32 *)(q + 0xC) = 0;
    *(s16 *)(q + 0x14) = -1;
    *(s16 *)(q + 0x16) = 2;
    *(s32 *)(q + 0x4C) = 0;
    *(s32 *)(q + 0x18) = 0;
    *(s32 *)(q + 0x54) = 0;
    *(s32 *)(q + 0x50) = 0;
    s_comb_800966A8((SVECTOR *)(r + RIDER_ROLL));
    Rider_FindGround(r);
    if (from == -1) {
        vx = ((W(RIDER_VELOCITY) >> 4) / 30) >> 6;
        vz = ((W(RIDER_VELOCITY + 8) >> 4) / 30) >> 6;
        W(RIDER_VELOCITY + 0x10) = SquareRoot12(vx * vx + vz * vz);
        RI_SPEED(r);
        RI_GRIND(r);
    } else {
        y = Ground_Height(pos, H(0x3C), q, 0);
        *(s32 *)(q + 0x4) = 0;
        *(s32 *)(q + 0xC) = 0;
        *(s16 *)(q + 0x14) = -1;
        *(s16 *)(q + 0x16) = 2;
        *(s32 *)(q + 0x4C) = 0;
        *(s32 *)(q + 0x18) = 0;
        *(s32 *)(q + 0x54) = 0;
        *(s32 *)(q + 0x50) = 0;
        y2 = Ground_Height(pos, H(0x3C), q, 1);
        if (*(s16 *)(q + 0x14) >= 0 && y2 < y && y2 >= W(0x30)) {
            y = y2;
        }
        pos[1] = y;
    }
    Camera_AddPoint(cam, pos);
    Figure_Play(r + RIDER_FIGURE, pose, a2, 0);
    keep = W(RIDER_BOARD_MATRIX + 0x18);
    W(RIDER_POSE) = pose;
    *(MATRIX *)(r + RIDER_MATRIX) = g_IdentityMatrix;
    *(MATRIX *)(r + RIDER_BOARD_MATRIX) = g_IdentityMatrix;
    RotMatrixY(H(RIDER_YAW), (MATRIX *)(r + RIDER_MATRIX));
    RotMatrixX(H(RIDER_TILT), (MATRIX *)(r + RIDER_BOARD_MATRIX));
    W(RIDER_BOARD_MATRIX + 0x18) = keep;
    W(RIDER_COORD) = 0;
    W(RIDER_BOARD_MATRIX - 4) = 0;
#if !defined(OVL_HP) && !defined(OVL_VS)
    if (H(RIDER_AIR) == 0 || H(RIDER_AIR) < 0) {
        flag = 1;
    } else {
        flag = H(RIDER_AIR) >= 3;
    }
    SnowSpray_Add(*(void **)(r + RIDER_SPRAY), pos[0] - prev[0], pos[1] - prev[1], pos[2] - prev[2], flag);
#endif
    for (i = 0; i < 2; i++) {
        /* motion states at 0x28 + n * 0x58: n = 1 -> 2, then 0 -> 1 */
        u8 *d = r + RIDER_LAST2 - i * 0x58;
        u8 *s = r + RIDER_LAST - i * 0x58;
        s32 k;
        for (k = 0; k < 0x28; k += 4) {
            *(s32 *)(d + k) = *(s32 *)(s + k);
        }
    }
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SetPose);
#endif
#undef RI_SPEED
#undef RI_GRIND
