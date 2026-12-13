/* for: comb free sbc2 vs */
#ifdef NON_MATCHING
/* Go on to the next view of the rider's camera */
void Camera_NextView(u8 *r) {
    u8 *c = *(u8 **)(r + RIDER_CAMERA);
    s32 dir = *(s16 *)(r + RIDER_YAW);

    switch (*(s16 *)c) {
    case 0:
        *(s16 *)c = 1;
        break;
    case 2:
        *(s16 *)c = 6;
        break;
    case 1:
    case 5:
    case 6:
        *(s16 *)c = 0;
        break;
    }
    if (*(s16 *)(r + RIDER_SWITCH) != 0) {
        dir += 0x800; /* riding backwards */
    }
    *(s32 *)(c + 0x118) = dir;
    *(s16 *)(c + 8) = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_NextView);
#endif
