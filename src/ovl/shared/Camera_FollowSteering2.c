/* for: bp hp omt sbc1 sbc2 tm */
extern s16 Camera_Smooth(Camera *obj, s16 v, s16 ref);

#ifdef NON_MATCHING
/* Camera follow (r->camera): smooth its pitch from the steering, turn
   towards the next course point (or the rider's heading once speeds.fast reaches
   t) by at most 0x5B a frame, and ease its height towards the limit */
void Camera_FollowSteering2(Rider *r, s32 steer, s32 t) {
    Camera *cam = r->camera;
    s16 pitch = cam->pitch;
    s32 yaw = cam->yaw;
    s32 h = cam->back;
    s32 *pt, ang, d, lim, i;
    VECTOR v;
    MATRIX *m = &cam->coord.coord;

    if (r->switched != 0) {
        steer = -steer;
    }
    pitch = Camera_Smooth(cam, (steer * 3600) >> 12, pitch);
    i = cam->newest + 1;
    pt = cam->points[0].pos;
    if (i < 4) {
        pt += i * 6;
    }
    v.vx = pt[0] - r->now.pos[0];
    v.vy = pt[1] - r->now.pos[1];
    v.vz = pt[2] - r->now.pos[2];
    if (r->speeds.fast < t) {
        ang = ratan2(v.vx, v.vz);
    } else if (r->switched == 0) {
        ang = r->turn.vy;
    } else {
        ang = r->turn.vy - 0x800;
    }
    d = ((ang - yaw) << 20) >> 20;
    if ((u32)(d + 0x5B) >= 0xB7) {
        yaw = d > 0 ? yaw + 0x5B : yaw - 0x5B;
    } else {
        yaw = ang;
    }
    yaw = (yaw << 20) >> 20;
    *m = g_IdentityMatrix;
    i = (pitch << 12) / 3600;
    if (r->velocity[1] < 0 && r->now.air != 0) {
        h += 10;
        lim = -cam->height;
        if (lim < h) {
            h = lim;
        }
    } else {
        h -= 5;
        lim = -cam->dist;
        if (h < lim) {
            h = lim;
        }
    }
    RotMatrixX(i, m);
    RotMatrixY(yaw, m);
    m->t[1] = h;
    cam->coord.super = 0;
    cam->coord.flag = 0;
    cam->turnX = i;
    cam->turnY = yaw;
    cam->turnZ = 0;
    cam->pitch = pitch;
    cam->yaw = yaw;
    cam->back = h;
    cam->piece = r->now.piece;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_FollowSteering2);
#endif
