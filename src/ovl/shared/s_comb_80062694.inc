/* Keep the rider's speed (r + 0x48E8, +0x48F0) below top: slow down by
   `cut`, more when a brake is on. air, half, quick: see the callers. */
static void s_comb_80062694_limit(u8 *r, s32 air, s32 half, s32 quick, s32 top) {
    s32 mode = *(s32 *)(r + 0x734);
    s32 vx, vz, v, cut = 0x62;

    if (half != 0) {
        top >>= 1;
    } else if (*(s32 *)(r + 0xC5C) < 0 && air == 0) {
        top = top * *(s16 *)(*(u8 **)(r + 0xC38) + 0xE) / 100;
    }
    vx = *(s32 *)(r + 0x48E8) >> 6;
    vz = *(s32 *)(r + 0x48F0) >> 6;
    v = SquareRoot12(vx * vx + vz * vz);
    if (*(s32 *)(r + 0x738) != 0) {
        if (mode == 3 || mode == 4) {
            top = 0;
            cut = *(s32 *)(r + 0x48FC) * (quick != 0 ? 4 : 1) / 100;
        } else if (mode == 1 || mode == 2 || v >= 0x3983) {
            top = 0;
            cut = *(s32 *)(r + 0x48FC) / 100;
        }
    }
    if (v < top && air == 0) {
        return;
    }
    if (v - top >= 0x5C1) {
        *(s32 *)(r + 0x48D8) = 0;
        *(s32 *)(r + 0x48E0) = 0;
        top = v - (half != 0 ? cut * 8 : cut);
    } else if (air != 0) {
        top = v - 0x170;
    }
    v >>= 6;
    top >>= 6;
    if (v > 0 && top > 0) {
        *(s32 *)(r + 0x48E8) = *(s32 *)(r + 0x48E8) * top / v;
        *(s32 *)(r + 0x48F0) = *(s32 *)(r + 0x48F0) * top / v;
    }
}
