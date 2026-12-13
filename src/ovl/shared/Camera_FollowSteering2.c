/* for: bp hp omt sbc1 sbc2 tm */
extern s16 Camera_Smooth(u8 *obj, s16 v, s16 ref);

#ifdef NON_MATCHING
/* Camera follow (camera at RIDER_CAMERA): smooth its pitch from the steering, turn
   towards the next course point (or the rider's heading once RIDER_FAST reaches
   t) by at most 0x5B a frame, and ease its height towards the limit */
void Camera_FollowSteering2(u8 *r, s32 steer, s32 t) {
    u8 *cam = *(u8 **)(r + RIDER_CAMERA);
    s16 pitch = *(s16 *)(cam + 0x114);
    s32 yaw = *(s32 *)(cam + 0x118);
    s32 h = *(s32 *)(cam + 0x11C);
    s32 *pt, ang, d, lim, i;
    VECTOR v;
    MATRIX *m = (MATRIX *)(cam + 0x38);

    if (*(s16 *)(r + RIDER_SWITCH) != 0) {
        steer = -steer;
    }
    pitch = Camera_Smooth(cam, (steer * 3600) >> 12, pitch);
    i = *(s32 *)(cam + 0x18C) + 1;
    pt = (s32 *)(cam + 0x12C);
    if (i < 4) {
        pt += i * 6;
    }
    v.vx = pt[0] - *(s32 *)(r + RIDER_POS);
    v.vy = pt[1] - *(s32 *)(r + 0x30);
    v.vz = pt[2] - *(s32 *)(r + 0x34);
    if (*(s32 *)(r + RIDER_FAST) < t) {
        ang = ratan2(v.vx, v.vz);
    } else if (*(s16 *)(r + RIDER_SWITCH) == 0) {
        ang = *(s16 *)(r + RIDER_YAW);
    } else {
        ang = *(s16 *)(r + RIDER_YAW) - 0x800;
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
    if (*(s32 *)(r + RIDER_VELOCITY + 0x4) < 0 && *(s16 *)(r + RIDER_AIR) != 0) {
        h += 10;
        lim = -*(s16 *)(cam + 0x86);
        if (lim < h) {
            h = lim;
        }
    } else {
        h -= 5;
        lim = -*(s16 *)(cam + 0x84);
        if (h < lim) {
            h = lim;
        }
    }
    RotMatrixX(i, m);
    RotMatrixY(yaw, m);
    m->t[1] = h;
    *(s32 *)(cam + 0x7C) = 0;
    *(s32 *)(cam + 0x34) = 0;
    *(s16 *)(cam + 0x2C) = i;
    *(s16 *)(cam + 0x2E) = yaw;
    *(s16 *)(cam + 0x30) = 0;
    *(s16 *)(cam + 0x114) = pitch;
    *(s32 *)(cam + 0x118) = yaw;
    *(s32 *)(cam + 0x11C) = h;
    *(s32 *)(cam + 0x1A4) = *(s16 *)(r + 0x3C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_FollowSteering2);
#endif
