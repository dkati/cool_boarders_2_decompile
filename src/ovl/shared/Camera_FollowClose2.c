/* for: bp hp omt sbc1 sbc2 tm */
extern s32 Vector_Length(s16 x, s16 y);
extern void World_TurnBackLong(VECTOR *v0, VECTOR *v1);
extern long catan();

#ifdef NON_MATCHING
/* Camera follow, normal mode. Pitch: aim at the slope towards the next
   course point, smoothed through a 4-frame history (a steady trend jumps
   ahead), moved at most 5 (15 while bouncing) a frame; `bounce` > 0 plays
   the landing bump (returns the frames left). Yaw follows the rider's
   heading by at most 0xAA a frame (at once in the air). hold != 0 keeps
   the angles. Then the camera matrix is built with the rider's tilt. */
s32 Camera_FollowClose2(Rider *r, s32 bounce, s32 hold) {
    u8 *cam = (u8 *)r->camera;
    s16 pitch = *(s16 *)(cam + 0x114);
    s32 yaw = *(s32 *)(cam + 0x118);
    s16 *h = *(s16 **)(cam + 0x110);
    MATRIX *m = (MATRIX *)(cam + 0x38);
    VECTOR v;
    s32 *pt;
    s32 i, j, dir, d, dist, a, tg, first, lim, step, px, tilt, head;

    if (hold == 0) {
        i = *(s32 *)(cam + 0x18C) + 1;
        pt = (s32 *)(cam + 0x12C);
        if (i < 4) {
            pt += i * 6;
        }
        v.vx = r->now.pos[0] - pt[0];
        v.vy = r->now.pos[1] - pt[1];
        v.vz = r->now.pos[2] - pt[2];
        World_TurnBackLong(&v, &v);
        dist = Vector_Length((s16)v.vx, (s16)v.vz);
        if (v.vz > 0) {
            dist = -dist;
        }
        a = dist != 0 ? catan((v.vy << 12) / dist) : 0;
        if (r->switched != 0) {
            a = -a;
        }
        tg = (a * 3600) >> 12;
        /* is the history moving steadily one way? */
        dir = 0;
        if (h[0] != pitch) {
            dir = pitch < h[0] ? 1 : -1;
        }
        for (i = 1; i < 4; i++) {
            if (h[i] != pitch) {
                d = pitch < h[i] ? 1 : -1;
                if (dir == 0) {
                    dir = d;
                } else if (dir * d < 0) {
                    dir = 0;
                    break;
                }
            }
        }
        if (dir != 0) {
            if (i != 4) {
                for (j = 3; j >= 0; j--) {
                    h[j] = pitch;
                }
            } else if (dir > 0) {
                for (i = 0; i < 4; i++) {
                    if (tg < h[i]) {
                        for (j = i; j < 4; j++) {
                            h[j] = tg;
                        }
                        break;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (h[i] < tg) {
                        for (j = i; j < 4; j++) {
                            h[j] = tg;
                        }
                        break;
                    }
                }
            }
        }
        first = h[0];
        for (i = 0; i < 3; i++) {
            h[i] = h[i + 1];
        }
        h[3] = tg;
        if (*(s32 *)(cam + 0x1A0) != 0 && bounce != 0 && *(s32 *)(cam + 0x19C) < 9) {
            lim = 15;
            step = bounce > 0 ? 15 : 5;
        } else {
            lim = 5;
            step = 5;
        }
        if (first >= pitch) {
            if (*(s32 *)(cam + 0x1A0) == -2) {
                *(s32 *)(cam + 0x1A0) = 0;
            }
            if (first - pitch > lim) {
                pitch += step;
            } else {
                pitch = first;
            }
        } else {
            if (*(s32 *)(cam + 0x1A0) == -1) {
                *(s32 *)(cam + 0x1A0) = -2;
            }
            if (pitch - first > lim) {
                pitch -= step;
            } else {
                pitch = first;
            }
        }
        if (bounce > 0) {
            if (*(s32 *)(cam + 0x194) == 0) {
                *(s32 *)(cam + 0x198) = 100;
                *(s32 *)(cam + 0x19C) = 10;
                *(s32 *)(cam + 0x1A0) = -1;
                *(s32 *)(cam + 0x194) = ~*(s32 *)(cam + 0x194);
            } else if (*(s32 *)(cam + 0x19C) != 0) {
                (*(s32 *)(cam + 0x19C))--;
            } else {
                d = *(s32 *)(cam + 0x198);
                if (d >= 11) {
                    d = 10;
                }
                *(s32 *)(cam + 0x198) -= d;
            }
            d = *(s32 *)(cam + 0x19C);
            if ((u32)(d - 7) < 2) {
                pitch += 60;
            }
            if (d == 0) {
                bounce--;
            }
        } else {
            bounce = 0;
            *(s32 *)(cam + 0x194) = 0;
            *(s32 *)(cam + 0x198) = 0;
            *(s32 *)(cam + 0x19C) = 0;
            *(s32 *)(cam + 0x1A0) = 0;
        }
        if (pitch > 800) {
            pitch = 800;
        }
        if (pitch < -800) {
            pitch = -800;
        }
        head = r->switched == 0 ? r->turn.vy : r->turn.vy - 0x800;
        d = ((head - yaw) << 20) >> 20;
        if ((r->now.air != 0 && r->spin != 0) || (u32)(d + 0xA9) < 0x153) {
            yaw = head;
        } else if (d > 0) {
            yaw += 0xAA;
        } else {
            yaw -= 0xAA;
        }
        yaw = (yaw << 20) >> 20;
    }
    *m = g_IdentityMatrix;
    px = (pitch << 16) / 57600;
    tilt = r->switched == 0 ? r->tilt : -r->tilt;
    *(s16 *)(cam + 0x2C) = px + tilt;
    *(s16 *)(cam + 0x2E) = 0;
    *(s16 *)(cam + 0x30) = 0;
    RotMatrixX(px, m);
    RotMatrixY(yaw - r->tiltYaw, m);
    RotMatrixX(r->tilt, m);
    RotMatrixY(r->tiltYaw, m);
    *(s32 *)(cam + 0x7C) = 0;
    *(s32 *)(cam + 0x34) = 0;
    *(s16 *)(cam + 0x114) = pitch;
    *(s32 *)(cam + 0x118) = yaw;
    m->t[1] = -*(s16 *)(cam + 0x84) - *(s32 *)(cam + 0x10);
    *(s32 *)(cam + 0x1A4) = r->now.piece;
    return bounce;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_FollowClose2);
#endif
