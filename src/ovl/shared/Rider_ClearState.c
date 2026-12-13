#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
#define B(o) (*(u8 *)((u8 *)p + (o)))

#ifdef NON_MATCHING
/* Reset the rider's state at the start (facing back if back is set) */
void Rider_ClearState(void *p, s32 back) {
    s32 i;
    s32 j;

    H(RIDER_ROLL) = 0;
    if (back) {
        H(RIDER_YAW) = 0x800;
    } else {
        H(RIDER_YAW) = 0;
    }
    W(RIDER_WIDTH - 0) = 0x1CC;
    H(RIDER_BACKWARDS) = 0xF;
    H(RIDER_PITCH) = 0;
    H(RIDER_TILT - 0) = 0;
    H(RIDER_TILT + 0x2 - 0) = 0;
    H(RIDER_TILT + 0x4 - 0) = 0;
    W(RIDER_PUSH - 0) = 0;
    W(RIDER_PUSH + 0x4 - 0) = 0;
    W(RIDER_PUSH + 0x8 - 0) = 0;
    W(RIDER_VELOCITY - 0) = 0;
    W(RIDER_VELOCITY + 0x4 - 0) = 0;
    W(RIDER_VELOCITY + 0x8 - 0) = 0;
    W(RIDER_SPEED - 0) = 0;
    W(RIDER_FALL_SPEED - 0) = 0;
    W(RIDER_MOVED) = 0;
    W(RIDER_SPIN_ANGLE) = 0;
    W(RIDER_FLIP_ANGLE) = 0;
    W(RIDER_FALL_KIND) = 0;
    W(RIDER_FALL) = 0;
    W(RIDER_LAST_FALL) = 0;
    W(RIDER_FLIP) = 0;
    W(RIDER_SPIN) = 0;
    W(RIDER_FLIPS) = 0;
    W(RIDER_HALF_TURNS) = 0;
    W(RIDER_CROUCHED) = 0;
    W(RIDER_TRICK_HELD) = 0;
    H(RIDER_WOBBLE) = 0;
    H(RIDER_WOBBLE_FROM) = 0;
    H(RIDER_SPIN_LEFT) = -1;
    H(RIDER_FLIP_LEFT) = -1;
    H(RIDER_POST_WAIT) = 0;
    H(RIDER_WAITING) = 1;
    H(RIDER_PUSH_OFF) = -1;
    H(RIDER_BONUS) = 0;
    H(RIDER_LAST_HIT) = 0;
    H(RIDER_HIT) = 0;
    H(RIDER_SLIDE_WAIT) = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            W(0x774 + i * 0x18 + j * 0xC) = 0;
            W(0x778 + i * 0x18 + j * 0xC) = 0;
            H(0x77C + i * 0x18 + j * 0xC) = 0;
            H(0x77E + i * 0x18 + j * 0xC) = 0;
        }
    }
    H(RIDER_JUMPING) = 0;
    H(0x1C) = -1;
    W(0x20) = 0;
    W(RIDER_LEAN_SIDE) = 0;
    H(RIDER_RAIL - 0) = 0;
    H(RIDER_LAST_RAIL - 0) = 0;
    H(RIDER_RAIL_YAW - 0) = 0;
    H(RIDER_RAIL_TILT - 0) = 0;
    H(RIDER_RAIL_SIDE - 0) = 0;
    H(RIDER_RAIL_POSE - 0) = 0;
    B(RIDER_RAIL_TABLE - 0) = 0;
    B(RIDER_RAIL_PART - 0) = 0;
    H(RIDER_SLIDING - 0) = 0;
}
#undef H
#undef W
#undef B
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_ClearState);
#endif
