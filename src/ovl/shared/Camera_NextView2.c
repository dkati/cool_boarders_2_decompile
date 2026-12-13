/* for: bp hp omt sbc1 tm */

#ifdef NON_MATCHING
/* Go on to the next view of the camera at RIDER_CAMERA (as Camera_NextView does),
   turned round when the rider goes backwards */
void Camera_NextView2(Rider *r) {
    s16 *cam = (s16 *)r->camera;
    s32 view = cam[0];
    s32 turn = r->turn.vy;

    switch (view) {
    case 0:
        view = 1;
        break;
    case 2:
        view = 6;
        break;
    case 1:
    case 5:
    case 6:
        view = 0;
        break;
    }
    cam[0] = view;
    if (r->switched != 0) {
        turn += 0x800;
    }
    *(s32 *)((u8 *)cam + 0x118) = turn;
    cam[4] = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_NextView2);
#endif
