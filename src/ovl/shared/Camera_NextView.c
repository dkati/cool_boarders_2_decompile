/* for: comb free sbc2 vs */
#ifdef NON_MATCHING
/* Go on to the next view of the rider's camera */
void Camera_NextView(Rider *r) {
    Camera *c = r->camera;
    s32 dir = r->turn.vy;

    switch (c->view) {
    case 0:
        c->view = 1;
        break;
    case 2:
        c->view = 6;
        break;
    case 1:
    case 5:
    case 6:
        c->view = 0;
        break;
    }
    if (r->switched != 0) {
        dir += 0x800; /* riding backwards */
    }
    c->yaw = dir;
    c->viewStep = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_NextView);
#endif
