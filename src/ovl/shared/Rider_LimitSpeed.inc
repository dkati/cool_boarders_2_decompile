/* Keep the rider's speed (RIDER_VELOCITY) below top: slow down by
   `cut`, more when a brake is on. air, half, quick: see the callers. */
static void Rider_SlowTo(Rider *r, s32 air, s32 half, s32 quick, s32 top) {
    s32 mode = r->fallKind;
    s32 vx, vz, v, cut = 0x62;

    if (half != 0) {
        top >>= 1;
    } else if (r->lean < 0 && air == 0) {
        top = top * *(s16 *)(r->skills + 0xE) / 100;
    }
    vx = r->velocity[0] >> 6;
    vz = r->velocity[2] >> 6;
    v = SquareRoot12(vx * vx + vz * vz);
    if (r->fall != 0) {
        if (mode == 3 || mode == 4) {
            top = 0;
            cut = r->fallSpeed * (quick != 0 ? 4 : 1) / 100;
        } else if (mode == 1 || mode == 2 || v >= 0x3983) {
            top = 0;
            cut = r->fallSpeed / 100;
        }
    }
    if (v < top && air == 0) {
        return;
    }
    if (v - top >= 0x5C1) {
        r->push[0] = 0;
        r->push[2] = 0;
        top = v - (half != 0 ? cut * 8 : cut);
    } else if (air != 0) {
        top = v - 0x170;
    }
    v >>= 6;
    top >>= 6;
    if (v > 0 && top > 0) {
        r->velocity[0] = r->velocity[0] * top / v;
        r->velocity[2] = r->velocity[2] * top / v;
    }
}
