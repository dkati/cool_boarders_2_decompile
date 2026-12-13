/* for: bp hp omt sbc1 sbc2 tm */
extern VECTOR g_StartCameraTurn2;

#ifdef NON_MATCHING
/* Set up the rider's camera (r->camera): it rises and rolls with
   speed above 70, and tilts up to 0x400 down below it */
void Camera_MoveAtStart2(Rider *r) {
    Camera *cam = r->camera;
    s16 speed = r->start->delay;
    VECTOR pos, rot;
    MATRIX *m = &cam->coord.coord;
    s32 d;

    memset(&rot, 0, sizeof(rot));
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = -cam->dist;
    pos = rot;
    rot = g_StartCameraTurn2;
    *m = g_IdentityMatrix;
    if (speed > 70) {
        pos.vy -= (speed - 70) * 100;
        rot.vz = (speed - 70) * 17;
    } else {
        d = (70 - speed) * 0xC00 / 70;
        rot.vx -= d > 0x400 ? 0x400 : d;
    }
    RotMatrixZ(rot.vz, m);
    RotMatrixX(rot.vx, m);
    m->t[0] = pos.vx;
    m->t[1] = pos.vy;
    cam->coord.super = 0;
    cam->coord.flag = 0;
    m->t[2] = pos.vz;
    cam->turnX = rot.vx;
    cam->turnY = rot.vy;
    cam->roll = 0;
    cam->turnZ = rot.vz;
    cam->piece = r->now.piece;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_MoveAtStart2);
#endif
