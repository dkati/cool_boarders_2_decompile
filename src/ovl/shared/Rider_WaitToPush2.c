/* for: bp hp omt sbc1 sbc2 tm */
extern void Figure_Play();
extern void Camera_FollowFar2();
extern void Camera_SetView();
extern void Rider_PushCopy2();

/* Before the start: turn with left/right of pad (pad 0 or 1), and a
   button press pushes the rider forward */
void Rider_WaitToPush2(Rider *p, s32 pad) {
    Camera *s = p->camera;
    s32 btn = p->now.keys;
    s32 old = p->last.keys;

    s32 k;

    p->turn.vx = 0;
    p->turn.vz = 0;
    World_SetTurn(&p->turn);

    if (btn & (g_Buttons[3] << pad * 16)) {
        p->turn.vy += 0x28;
    }
    if (btn & (g_Buttons[2] << pad * 16)) {
        p->turn.vy -= 0x28;
    }
    p->coord.coord = g_IdentityMatrix;
    RotMatrixY(p->turn.vy, &p->coord.coord);
    p->coord.flag = 0;
    k = p->switched + 7;
    p->figure.pose = k;
    Rider_GetSlope2(p);
    Figure_Play(&p->figure, k, 2, 0);
    Camera_FollowFar2(p, 0, 0);
    *FROM32(s32 *, s->super) = 0;
    if ((btn ^ old) & btn & (g_Buttons[5] << pad * 16)) {
        Camera_SetView(p, 0);
        Rider_PushCopy2(p, 0);
        Rider_PushCopy2(p, 0);
        Rider_PushCopy2(p, 0);
        Rider_PushCopy2(p, 0);
    }
}
