/* for: bp hp omt sbc1 sbc2 tm */
extern long SquareRoot12(long v);

#ifdef NON_MATCHING
/* Slow the rider down to its top speed: to half of it when `slow`, to a
   standstill in a fall (r->fall: kinds 1 and 2 slide, 3 and 4 stop four
   times as hard with `keys`). Far above the top speed it goes step by
   step. `brake`: lose speed in any case. a4 and a5 are not used. */
void Rider_LimitSpeed2(Rider *r, s32 brake, s32 slow, s32 keys, s32 a4, s32 a5) {
    s32 top = r->speeds.topSpeed;
    s32 step = 0x62;
    s32 vx, vz, v, a, b;

    if (slow != 0) {
        top >>= 1;
    } else if (r->lean < 0 && brake == 0) {
        top = top * *(s16 *)(r->skills + 0xE) / 100;
    }
    vx = r->velocity[0] >> 6;
    vz = r->velocity[2] >> 6;
    v = SquareRoot12(vx * vx + vz * vz);
    if (r->fall != 0) {
        switch (r->fallKind) {
        case 3:
        case 4:
            top = 0;
            step = r->fallSpeed * (keys != 0 ? 4 : 1) / 100;
            break;
        default:
            if (v < 0x3983) {
                break;
            }
            /* fall through */
        case 1:
        case 2:
            top = 0;
            step = r->fallSpeed / 100;
            break;
        }
    }
    if (v < top && brake == 0) {
        return;
    }
    if (v - top >= 0x5C1) {
        r->push[0] = 0;
        r->push[2] = 0;
        top = v - (slow != 0 ? step * 8 : step);
    } else if (brake != 0) {
        top = v - 0x170;
    }
    a = v >> 6;
    b = top >> 6;
    if (a > 0 && b > 0) {
        r->velocity[0] = r->velocity[0] * b / a;
        r->velocity[2] = r->velocity[2] * b / a;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LimitSpeed2);
#endif
