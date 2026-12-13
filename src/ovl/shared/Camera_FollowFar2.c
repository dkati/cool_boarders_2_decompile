/* for: bp hp omt sbc1 sbc2 tm */
extern long SquareRoot0();
extern s16 Camera_Smooth(Camera *obj, s16 v, s16 ref);

#ifdef NON_MATCHING
/* Camera follow, slope mode: the pitch follows the slope between the last
   two course points (at most 800 either way), the yaw turns towards the
   next point (or the rider's heading once speeds.fast reaches t) by at most 0x5B
   a frame, and the height eases to the limit. hold != 0 keeps the angles.
   HP adds the rider's climb to the slope and sets the height at once; HP, OMT
   and SBC1 always turn towards the next point. */
void Camera_FollowFar2(Rider *r, s32 t, s32 hold) {
    Camera *cam = r->camera;
    s16 pitch = cam->pitch;
    s32 yaw = cam->yaw;
    s32 h = cam->back;
    s16 c3c = r->now.piece;
    s16 c3e = r->now.air;
    s32 *a, *b, *pt;
    s32 i, j, dx, dz, dist, ang, d, lim MAYBE_UNUSED, x;
    MATRIX *m = &cam->coord.coord;

    if (hold == 0) {
        i = cam->newest;
        j = i - 3;
        if (j < 0) {
            j = i + 1;
        }
        a = cam->points[i].pos;
        b = cam->points[j].pos;
        dx = a[0] - b[0];
        dz = a[2] - b[2];
        dist = SquareRoot0(dx * dx + dz * dz);
#ifdef OVL_HP
        d = a[1] - b[1];
        if (c3e != 0) {
            d += (r->now.height - r->now.pos[1]) * 2;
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
        i = cam->newest + 1;
        pt = cam->points[0].pos;
        if (i < 4) {
            pt += i * 6;
        }
#if defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_SBC1)
        ang = ratan2(pt[0] - r->now.pos[0], pt[2] - r->now.pos[2]);
#else
        if (r->speeds.fast < t) {
            ang = ratan2(pt[0] - r->now.pos[0], pt[2] - r->now.pos[2]);
        } else if (r->switched == 0) {
            ang = r->turn.vy;
        } else {
            ang = r->turn.vy - 0x800;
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
        h = -cam->dist;
#else
        if (r->velocity[1] < 0 && c3e != 0) {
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
#endif
    }
    *m = g_IdentityMatrix;
    i = (pitch << 12) / 3600;
    RotMatrixX(i, m);
    RotMatrixY((s16)yaw, m);
    m->t[1] = h;
    cam->coord.super = 0;
    cam->coord.flag = 0;
    cam->turnX = i;
    cam->turnY = yaw;
    cam->turnZ = 0;
    cam->pitch = pitch;
    cam->yaw = yaw;
    cam->back = h;
    cam->piece = c3c;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_FollowFar2);
#endif
