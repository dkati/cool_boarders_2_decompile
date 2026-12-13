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
/* Move the rider's camera (r->camera) for one frame. Its state: 0 and 6
   follow from a distance that depends on speed, 1 follows closely, 2 looks
   straight down, 5 is run by CAM_5 in the modes that have it (else it stays).
   cam 8 counts the 4 frames in which the view turns round. hold != 0 keeps the
   picture's roll. Returns what CAM_5 returns, else -1 (0 while the
   start camera runs). */
s32 Camera_Move(Rider *r, s32 hold) {
    Camera *cam = r->camera;
    s32 turn = r->wobbleFrom;
    s32 turn0 = r->wobble;
    s32 view = cam->view;
    s32 ret = 0;
    s32 roll, n, pose, vx, vz, d;
    MATRIX *m;
    s16 *ang = &r->tilt;
    s16 keep;
#if OVL_RIDER == 0 || OVL_RIDER == 2
    u16 tilt0, tilt1;
#endif

    if (r->start->delay >= 0) {
        roll = 0;
        CAM_START(r);
    } else {
        n = cam->unk8;
        if (n >= 0) {
            n++;
            if (n < 4) {
                d = view == 0 ? n : 4 - n;
                *(u16 *)&cam->dist = *(u16 *)&cam->height = d * TURN_PROJ / 4 + 0xFA;
                cam->from[2] = TURN_DIST(d);
                cam->at[2] = 0;
                view = 1;
            } else {
                Camera_SetView(r, view);
                n = -1;
            }
            cam->unk8 = n;
        }
        pose = r->figure.pose;
        if (pose >= 0x2C) {
            pose -= 0x2A;
        }
        ret = -1;
        switch (view) {
        case 5:
#ifdef CAM_5
            ret = CAM_5(r);
#endif
            cam->close = 0;
            break;
        case 2:
            m = &cam->coord.coord;
            *m = g_IdentityMatrix;
            RotMatrixX(0x400, m);
            m->t[1] = -1000;
            cam->coord.super = 0;
            cam->coord.flag = 0;
            cam->piece = r->now.piece;
            cam->close = 0;
            break;
        case 1:
            if (pose == 7) {
                ang[1] += r->switched == 0 ? 0xAA : -0xAA;
            } else if (pose == 8) {
                ang[1] = ang[0] + ang[1] - ((ang[0] + ang[1]) >> 2);
            } else {
                ang[1] = ang[0];
            }
            keep = ang[0];
#if OVL_RIDER == 0 || OVL_RIDER == 2
            tilt0 = *(u16 *)&r->turn.vx;
            tilt1 = *(u16 *)&r->turn.vz;
            *(u16 *)&r->turn.vx = 0;
            *(u16 *)&r->turn.vz = 0;
#endif
            ang[1] = ang[1] << 20 >> 20;
            ang[0] = ang[1];
#if OVL_RIDER == 0 || OVL_RIDER == 2
            World_SetTurn(&r->turn);
            *(u16 *)&r->turn.vx = tilt0;
            *(u16 *)&r->turn.vz = tilt1;
#endif
            cam->close = CAM_CLOSE(r, cam->close, hold);
            ang[0] = keep;
            break;
        case 0:
        case 6:
            vx = r->velocity[0] >> 6;
            vz = r->velocity[2] >> 6;
            d = SquareRoot12(vx * vx + vz * vz) * 36 / 10;
            CAM_FAR(r, d * 17 / 11, hold);
            cam->close = 0;
            if (view == 6) {
                cam->coord.coord.t[1] += 50;
            }
            break;
        }
        if (hold == 0 && cam->view != 5) {
            roll = 0;
            if (cam->view == 1) {
                roll = r->leanSide;
                if (r->switched == 0) {
                    roll = -roll;
                }
                roll = roll * 3 * 0x78;
                if (turn0 != 0) {
                    roll += (turn - turn0) * (0x5A - roll / 4096) << 7;
                }
            }
            cam->roll = roll;
        } else {
            roll = cam->roll;
        }
    }
    if (*(s32 * *)&cam->super != NULL) { /* empty in view 5; the PS1 wrote to address 0 */
        **(s32 * *)&cam->super = 0;
    }
    GsSetRefView2L(cam->from);
    cam->roll = roll;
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
