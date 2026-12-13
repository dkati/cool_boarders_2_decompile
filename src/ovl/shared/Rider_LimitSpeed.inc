/* Keep the rider's speed (RIDER_VELOCITY) below top: slow down by
   `cut`, more when a brake is on. air, half, quick: see the callers. */
static void Rider_SlowTo(u8 *r, s32 air, s32 half, s32 quick, s32 top) {
    s32 mode = *(s32 *)(r + RIDER_FALL_KIND);
    s32 vx, vz, v, cut = 0x62;

    if (half != 0) {
        top >>= 1;
    } else if (*(s32 *)(r + RIDER_LEAN) < 0 && air == 0) {
        top = top * *(s16 *)(*(u8 **)(r + RIDER_SKILLS) + 0xE) / 100;
    }
    vx = *(s32 *)(r + RIDER_VELOCITY) >> 6;
    vz = *(s32 *)(r + RIDER_VELOCITY + 0x8) >> 6;
    v = SquareRoot12(vx * vx + vz * vz);
    if (*(s32 *)(r + RIDER_FALL) != 0) {
        if (mode == 3 || mode == 4) {
            top = 0;
            cut = *(s32 *)(r + RIDER_FALL_SPEED) * (quick != 0 ? 4 : 1) / 100;
        } else if (mode == 1 || mode == 2 || v >= 0x3983) {
            top = 0;
            cut = *(s32 *)(r + RIDER_FALL_SPEED) / 100;
        }
    }
    if (v < top && air == 0) {
        return;
    }
    if (v - top >= 0x5C1) {
        *(s32 *)(r + RIDER_PUSH) = 0;
        *(s32 *)(r + RIDER_PUSH + 0x8) = 0;
        top = v - (half != 0 ? cut * 8 : cut);
    } else if (air != 0) {
        top = v - 0x170;
    }
    v >>= 6;
    top >>= 6;
    if (v > 0 && top > 0) {
        *(s32 *)(r + RIDER_VELOCITY) = *(s32 *)(r + RIDER_VELOCITY) * top / v;
        *(s32 *)(r + RIDER_VELOCITY + 0x8) = *(s32 *)(r + RIDER_VELOCITY + 0x8) * top / v;
    }
}
