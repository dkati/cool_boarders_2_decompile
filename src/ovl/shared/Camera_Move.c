/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#if defined(OVL_VS)
#define TURN_PROJ 150
#define TURN_DIST(d) ((d) * 9 * 65 / 4)
#else
#define TURN_PROJ 100
#define TURN_DIST(d) ((d) << 7)
#endif
#if defined(OVL_FREE) || defined(OVL_HP)
#define CAM_5 TrackCamera_Move
#elif defined(OVL_OMT)
#define CAM_5 TrackCamera_Move2
#endif
#define CAM_START BY_RIDER(Camera_MoveAtStart, Camera_MoveAtStart2, Camera_MoveAtStart2, Camera_MoveAtStart2)
#define CAM_CLOSE BY_RIDER(Camera_FollowClose, Camera_FollowClose2, Camera_FollowClose2, Camera_FollowClose2)
#define CAM_FAR BY_RIDER(Camera_FollowFar, Camera_FollowFar2, Camera_FollowFar2, Camera_FollowFar2)

extern void Camera_SetView();
extern void World_SetTurn(SVECTOR *r);
extern long SquareRoot12();

extern void GsSetRefView2L();
#ifdef CAM_5
extern s32 CAM_5();
#endif

#ifdef NON_MATCHING
/* Move the rider's camera (pointer at RIDER_CAMERA) for one frame. Its state: 0 and 6
   follow from a distance that depends on speed, 1 follows closely, 2 looks
   straight down, 5 is run by CAM_5 in the modes that have it (else it stays).
   cam 8 counts the 4 frames in which the view turns round. hold != 0 keeps the
   picture's roll. Returns what CAM_5 returns, else -1 (0 while the
   start camera runs). */
s32 Camera_Move(u8 *r, s32 hold) {
    u8 *cam = *(u8 **)(r + RIDER_CAMERA);
    s32 turn = *(s16 *)(r + RIDER_WOBBLE_FROM);
    s32 turn0 = *(s16 *)(r + RIDER_WOBBLE);
    s32 view = *(s16 *)cam;
    s32 ret = 0;
    s32 roll, n, pose, vx, vz, d;
    MATRIX *m;
    s16 *ang = (s16 *)(r + RIDER_TILT);
    s16 keep;
#if OVL_RIDER == 0 || OVL_RIDER == 2
    u16 tilt0, tilt1;
#endif

    if (*(s16 *)(*(u8 **)(r + RIDER_START) + 0x64) >= 0) {
        roll = 0;
        CAM_START(r);
    } else {
        n = *(s16 *)(cam + 8);
        if (n >= 0) {
            n++;
            if (n < 4) {
                d = view == 0 ? n : 4 - n;
                *(u16 *)(cam + 0x84) = *(u16 *)(cam + 0x86) = d * TURN_PROJ / 4 + 0xFA;
                *(s32 *)(cam + 0x14) = TURN_DIST(d);
                *(s32 *)(cam + 0x20) = 0;
                view = 1;
            } else {
                Camera_SetView(r, view);
                n = -1;
            }
            *(s16 *)(cam + 8) = n;
        }
        pose = *(s32 *)(r + RIDER_POSE);
        if (pose >= 0x2C) {
            pose -= 0x2A;
        }
        ret = -1;
        switch (view) {
        case 5:
#ifdef CAM_5
            ret = CAM_5(r);
#endif
            *(s32 *)(cam + 0x190) = 0;
            break;
        case 2:
            m = (MATRIX *)(cam + 0x38);
            *m = g_IdentityMatrix;
            RotMatrixX(0x400, m);
            m->t[1] = -1000;
            *(s32 *)(cam + 0x7C) = 0;
            *(s32 *)(cam + 0x34) = 0;
            *(s32 *)(cam + 0x1A4) = *(s16 *)(r + 0x3C);
            *(s32 *)(cam + 0x190) = 0;
            break;
        case 1:
            if (pose == 7) {
                ang[1] += *(s16 *)(r + RIDER_SWITCH) == 0 ? 0xAA : -0xAA;
            } else if (pose == 8) {
                ang[1] = ang[0] + ang[1] - ((ang[0] + ang[1]) >> 2);
            } else {
                ang[1] = ang[0];
            }
            keep = ang[0];
#if OVL_RIDER == 0 || OVL_RIDER == 2
            tilt0 = *(u16 *)(r + RIDER_ROLL);
            tilt1 = *(u16 *)(r + RIDER_PITCH);
            *(u16 *)(r + RIDER_ROLL) = 0;
            *(u16 *)(r + RIDER_PITCH) = 0;
#endif
            ang[1] = ang[1] << 20 >> 20;
            ang[0] = ang[1];
#if OVL_RIDER == 0 || OVL_RIDER == 2
            World_SetTurn((SVECTOR *)(r + RIDER_ROLL));
            *(u16 *)(r + RIDER_ROLL) = tilt0;
            *(u16 *)(r + RIDER_PITCH) = tilt1;
#endif
            *(s32 *)(cam + 0x190) = CAM_CLOSE(r, *(s32 *)(cam + 0x190), hold);
            ang[0] = keep;
            break;
        case 0:
        case 6:
            vx = *(s32 *)(r + RIDER_VELOCITY) >> 6;
            vz = *(s32 *)(r + RIDER_VELOCITY + 0x8) >> 6;
            d = SquareRoot12(vx * vx + vz * vz) * 36 / 10;
            CAM_FAR(r, d * 17 / 11, hold);
            *(s32 *)(cam + 0x190) = 0;
            if (view == 6) {
                *(s32 *)(cam + 0x50) += 50;
            }
            break;
        }
        if (hold == 0 && *(s16 *)cam != 5) {
            roll = 0;
            if (*(s16 *)cam == 1) {
                roll = *(s32 *)(r + RIDER_LEAN_SIDE);
                if (*(s16 *)(r + RIDER_SWITCH) == 0) {
                    roll = -roll;
                }
                roll = roll * 3 * 0x78;
                if (turn0 != 0) {
                    roll += (turn - turn0) * (0x5A - roll / 4096) << 7;
                }
            }
            *(s32 *)(cam + 0x24) = roll;
        } else {
            roll = *(s32 *)(cam + 0x24);
        }
    }
    if (*(s32 **)(cam + 0x28) != NULL) { /* empty in view 5; the PS1 wrote to address 0 */
        **(s32 **)(cam + 0x28) = 0;
    }
    GsSetRefView2L(cam + 0xC);
    *(s32 *)(cam + 0x24) = roll;
    return ret;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_Move);
#endif
#undef TURN_PROJ
#undef TURN_DIST
#undef CAM_5
#undef CAM_START
#undef CAM_CLOSE
#undef CAM_FAR
