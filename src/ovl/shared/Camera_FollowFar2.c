/* for: bp hp omt sbc1 sbc2 tm */
extern long SquareRoot0();
extern s16 Camera_Smooth(u8 *obj, s16 v, s16 ref);

#ifdef NON_MATCHING
/* Camera follow, slope mode: the pitch follows the slope between the last
   two course points (at most 800 either way), the yaw turns towards the
   next point (or the rider's heading once RIDER_FAST reaches t) by at most 0x5B
   a frame, and the height eases to the limit. hold != 0 keeps the angles.
   HP adds the rider's climb to the slope and sets the height at once; HP, OMT
   and SBC1 always turn towards the next point. */
void Camera_FollowFar2(u8 *r, s32 t, s32 hold) {
    u8 *cam = *(u8 **)(r + RIDER_CAMERA);
    s16 pitch = *(s16 *)(cam + 0x114);
    s32 yaw = *(s32 *)(cam + 0x118);
    s32 h = *(s32 *)(cam + 0x11C);
    s16 c3c = *(s16 *)(r + 0x3C);
    s16 c3e = *(s16 *)(r + RIDER_AIR);
    s32 *a, *b, *pt;
    s32 i, j, dx, dz, dist, ang, d, lim, x;
    MATRIX *m = (MATRIX *)(cam + 0x38);

    if (hold == 0) {
        i = *(s32 *)(cam + 0x18C);
        j = i - 3;
        if (j < 0) {
            j = i + 1;
        }
        a = (s32 *)(cam + 0x12C + i * 0x18);
        b = (s32 *)(cam + 0x12C + j * 0x18);
        dx = a[0] - b[0];
        dz = a[2] - b[2];
        dist = SquareRoot0(dx * dx + dz * dz);
#ifdef OVL_HP
        d = a[1] - b[1];
        if (c3e != 0) {
            d += (*(s32 *)(r + 0x74) - *(s32 *)(r + 0x30)) * 2;
        }
        ang = ratan2(d, dist);
#else
        ang = dist >= 11 ? ratan2(a[1] - b[1], dist) : 0;
#endif
        x = (ang * 3600) >> 12;
        if (x > 0) {
            if (x > 800) {
                x = 800;
            }
        } else if (x < -800) {
            x = -800;
        }
        pitch = Camera_Smooth(cam, x, pitch);
        i = *(s32 *)(cam + 0x18C) + 1;
        pt = (s32 *)(cam + 0x12C);
        if (i < 4) {
            pt += i * 6;
        }
#if defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_SBC1)
        ang = ratan2(pt[0] - *(s32 *)(r + RIDER_POS), pt[2] - *(s32 *)(r + 0x34));
#else
        if (*(s32 *)(r + RIDER_FAST) < t) {
            ang = ratan2(pt[0] - *(s32 *)(r + RIDER_POS), pt[2] - *(s32 *)(r + 0x34));
        } else if (*(s16 *)(r + RIDER_SWITCH) == 0) {
            ang = *(s16 *)(r + RIDER_YAW);
        } else {
            ang = *(s16 *)(r + RIDER_YAW) - 0x800;
        }
#endif
        d = ((ang - yaw) << 20) >> 20;
        if ((u32)(d + 0x5B) >= 0xB7) {
            yaw = d > 0 ? yaw + 0x5B : yaw - 0x5B;
        } else {
            yaw = ang;
        }
        yaw = (yaw << 20) >> 20;
#ifdef OVL_HP
        h = -*(s16 *)(cam + 0x84);
#else
        if (*(s32 *)(r + RIDER_VELOCITY + 0x4) < 0 && c3e != 0) {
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
#endif
    }
    *m = g_IdentityMatrix;
    i = (pitch << 12) / 3600;
    RotMatrixX(i, m);
    RotMatrixY((s16)yaw, m);
    m->t[1] = h;
    *(s32 *)(cam + 0x7C) = 0;
    *(s32 *)(cam + 0x34) = 0;
    *(s16 *)(cam + 0x2C) = i;
    *(s16 *)(cam + 0x2E) = yaw;
    *(s16 *)(cam + 0x30) = 0;
    *(s16 *)(cam + 0x114) = pitch;
    *(s32 *)(cam + 0x118) = yaw;
    *(s32 *)(cam + 0x11C) = h;
    *(s32 *)(cam + 0x1A4) = c3c;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_FollowFar2);
#endif
