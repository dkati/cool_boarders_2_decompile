/* for: bp hp omt sbc1 sbc2 tm */
#define W(o) (*(s32 *)(r + (o)))
extern long SquareRoot12(long v);

#ifdef NON_MATCHING
/* Slow the rider down to its top speed: to half of it when `slow`, to a
   standstill in a fall (W(RIDER_FALL): kinds 1 and 2 slide, 3 and 4 stop four
   times as hard with `keys`). Far above the top speed it goes step by
   step. `brake`: lose speed in any case. a4 and a5 are not used. */
void Rider_LimitSpeed2(u8 *r, s32 brake, s32 slow, s32 keys, s32 a4, s32 a5) {
    s32 top = W(RIDER_TOP_SPEED);
    s32 step = 0x62;
    s32 vx, vz, v, a, b;

    if (slow != 0) {
        top >>= 1;
    } else if (W(RIDER_LEAN) < 0 && brake == 0) {
        top = top * *(s16 *)(*(u8 **)(r + RIDER_SKILLS) + 0xE) / 100;
    }
    vx = W(RIDER_VELOCITY) >> 6;
    vz = W(RIDER_VELOCITY + 0x8) >> 6;
    v = SquareRoot12(vx * vx + vz * vz);
    if (W(RIDER_FALL) != 0) {
        switch (W(RIDER_FALL_KIND)) {
        case 3:
        case 4:
            top = 0;
            step = W(RIDER_FALL_SPEED) * (keys != 0 ? 4 : 1) / 100;
            break;
        default:
            if (v < 0x3983) {
                break;
            }
        case 1:
        case 2:
            top = 0;
            step = W(RIDER_FALL_SPEED) / 100;
            break;
        }
    }
    if (v < top && brake == 0) {
        return;
    }
    if (v - top >= 0x5C1) {
        W(RIDER_PUSH) = 0;
        W(RIDER_PUSH + 0x8) = 0;
        top = v - (slow != 0 ? step * 8 : step);
    } else if (brake != 0) {
        top = v - 0x170;
    }
    a = v >> 6;
    b = top >> 6;
    if (a > 0 && b > 0) {
        W(RIDER_VELOCITY) = W(RIDER_VELOCITY) * b / a;
        W(RIDER_VELOCITY + 0x8) = W(RIDER_VELOCITY + 0x8) * b / a;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LimitSpeed2);
#endif
#undef W
