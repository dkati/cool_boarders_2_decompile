/* for: bp hp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
extern void Figure_Play();
extern void Camera_FollowFar2();
extern void Camera_SetView();
extern void Rider_PushCopy2();

/* Before the start: turn with left/right of pad (pad 0 or 1), and a
   button press pushes the rider forward */
void Rider_WaitToPush2(void *p, s32 pad) {
    u8 *s = *(u8 **)((u8 *)p + RIDER_CAMERA);
    s32 btn = W(RIDER_KEYS);
    s32 old = W(RIDER_LAST);

    s32 k;

    H(RIDER_ROLL) = 0;
    H(RIDER_PITCH) = 0;
    s_comb_800966A8((SVECTOR *)((u8 *)p + 0x1D8));

    if (btn & (g_Buttons[3] << pad * 16)) {
        H(RIDER_YAW) += 0x28;
    }
    if (btn & (g_Buttons[2] << pad * 16)) {
        H(RIDER_YAW) -= 0x28;
    }
    *(MATRIX *)((u8 *)p + 0x18C) = g_IdentityMatrix;
    RotMatrixY(H(RIDER_YAW), (MATRIX *)((u8 *)p + 0x18C));
    W(RIDER_COORD) = 0;
    k = H(RIDER_SWITCH) + 7;
    W(RIDER_POSE) = k;
    Rider_GetSlope2(p);
    Figure_Play((u8 *)p + 0x1E4, k, 2, 0);
    Camera_FollowFar2(p, 0, 0);
    **(s32 **)(s + 0x28) = 0;
    if ((btn ^ old) & btn & (g_Buttons[5] << pad * 16)) {
        Camera_SetView(p, 0);
        Rider_PushCopy2(p, 0);
        Rider_PushCopy2(p, 0);
        Rider_PushCopy2(p, 0);
        Rider_PushCopy2(p, 0);
    }
}
#undef H
#undef W
